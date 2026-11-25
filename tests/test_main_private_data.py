from pathlib import Path
import contextlib
import hashlib
import io
import json
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import main_private_data as private
from types import SimpleNamespace
ai = SimpleNamespace(TEXT_VRAM=0x80002DB0, DATA_VRAM=0x8002AB40, DATA_ROM=0x2AB40,
                     SECTION=".main_private_ai_data")


def elf(entries, *, kind=2):
    names = b"\0.shstrtab\0" + b"".join(e[0].encode() + b"\0" for e in entries)
    entries = [(".shstrtab", 3, 0, 0, names, 1, 0, 0, 0)] + entries
    body = bytearray(52)
    headers = [(0,) * 10]
    for name, type_, flags, address, payload, alignment, link, info, width in entries:
        body.extend(bytes(-len(body) % max(alignment, 1)))
        headers.append((names.index(name.encode() + b"\0"), type_, flags, address,
                        len(body), len(payload), link, info, alignment, width))
        body.extend(payload)
    body.extend(bytes(-len(body) % 4))
    offset = len(body)
    body.extend(b"".join(struct.pack(">10I", *h) for h in headers))
    body[:52] = struct.pack(">16sHHIIIIIHHHHHH", b"\x7fELF\x01\x02\x01" + bytes(9),
                            kind, 8, 1, 0, 0, offset, 0, 52, 0, 0, 40, len(headers), 1)
    return bytes(body)


def executable(*, flags=1, address=ai.DATA_VRAM, data=bytes(16), alignment=16,
               main_flags=7, main_address=ai.TEXT_VRAM, omit=False, extra=False):
    backing = bytes(ai.DATA_VRAM + 16 - ai.TEXT_VRAM)
    entries = [(".main", 1, main_flags, main_address, backing, 16, 0, 0, 0)]
    if not omit:
        entries.append((ai.SECTION, 1, flags, address, data, alignment, 0, 0, 0))
    if extra:
        entries.append((".main_private_unreviewed", 1, 1, address, bytes(16), 16, 0, 0, 0))
    return elf(entries)


SOURCE = "src/main/another_unit.c"


def manifest(root, data=bytes(16)):
    evidence = root / "docs/evidence/private.md"
    evidence.parent.mkdir(parents=True, exist_ok=True); evidence.write_text("Reviewed ownership fixture")
    unit = {"sources": [SOURCE, "src/done/main/another_unit.c"],
            "evidence_reference": "docs/evidence/private.md",
            "sections": [{"input": ".data", "output": ai.SECTION, "vram": hex(ai.DATA_VRAM),
                          "rom_offset": hex(ai.DATA_ROM), "size": 16, "alignment": 16, "flags": 3,
                          "sha256": hashlib.sha256(data).hexdigest()}]}
    path = root / private.MANIFEST; path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"schema_version": 1, "units": [unit]}))
    return unit


class PrivateDataTests(unittest.TestCase):
    def test_expected_data_requires_the_reviewed_rom_digest(self):
        data = bytes(range(16)); rom = bytes(ai.DATA_ROM) + data
        with tempfile.TemporaryDirectory() as temporary:
            unit = manifest(Path(temporary), data)
            self.assertEqual(private.expected_data(unit["sections"][0], rom), data)
            with self.assertRaisesRegex(ValueError, "digest"):
                private.expected_data(unit["sections"][0], rom[:-1])

    def test_manifest_fails_closed_on_unreviewed_ambiguous_or_invalid_mapping(self):
        mutations = [lambda u: u.update(evidence_reference="docs/evidence/missing.md"),
                     lambda u: u.update(sources=["../other.c"]),
                     lambda u: u["sources"].append(SOURCE),
                     lambda u: u["sections"][0].update(output=".main"),
                     lambda u: u["sections"][0].update(flags=True),
                     lambda u: u["sections"][0].update(vram="0x8002AB41"),
                     lambda u: u["sections"].append(dict(u["sections"][0]))]
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            for mutate in mutations:
                unit = manifest(root); mutate(unit)
                (root / private.MANIFEST).write_text(json.dumps({"schema_version":1,"units":[unit]}))
                with self.subTest(mutate=mutate), self.assertRaises(ValueError): private.mappings(root)
            manifest(root)
            self.assertIsNone(private.mapping(root, "src/main/unreviewed.c"))
            with self.assertRaisesRegex(ValueError, "both"):
                private.active_units(root, [SOURCE, "src/done/main/another_unit.c"])

    def test_linker_selects_exact_active_object_and_does_not_rewrite_unchanged_file(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); manifest(root); output = root / "generated.ld"
            private.linker(root, output, [SOURCE]); stamp = output.stat().st_mtime_ns
            self.assertIn("build/us/src/main/another_unit.o(.data)", output.read_text())
            self.assertIn('(INFO)', output.read_text())
            private.linker(root, output, [SOURCE]); self.assertEqual(stamp, output.stat().st_mtime_ns)
            private.linker(root, output, []); self.assertNotIn(ai.SECTION, output.read_text())

    def verify(self, blob, *, rom=None):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); manifest(root)
            output = root / "linked.elf"; output.write_bytes(blob)
            with patch.object(private, "validated_rom", return_value=bytes(ai.DATA_ROM+16) if rom is None else rom), contextlib.redirect_stdout(io.StringIO()):
                private.verify(root, output, [SOURCE])

    def test_integration_checks_info_contract_and_backing(self):
        self.verify(executable())
        for kwargs in [{"flags":3}, {"address":ai.DATA_VRAM+16}, {"data":b"\1"+bytes(15)},
                       {"data":bytes(32)}, {"alignment":8}, {"main_flags":1}, {"omit":True}, {"extra":True}]:
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError): self.verify(executable(**kwargs))
        for offset in [ai.DATA_ROM, ai.DATA_ROM+15]:
            rom=bytearray(ai.DATA_ROM+16); rom[offset]=1
            with self.subTest(offset=offset), self.assertRaises(ValueError): self.verify(executable(),rom=bytes(rom))

    def test_malformed_elf_and_duplicate_section_rejected(self):
        valid = executable()
        for length in [0, 51, 52, len(valid)-1]:
            with self.subTest(length=length), self.assertRaises(ValueError): private.sections(valid[:length],2)
        h=struct.unpack_from(">16sHHIIIIIHHHHHH",valid); blob=bytearray(valid)
        blob[h[6]+3*40:h[6]+4*40]=blob[h[6]+2*40:h[6]+3*40]
        with self.assertRaisesRegex(ValueError,"duplicate"): private.sections(bytes(blob),2)

    def test_rom_checksum_and_size_required(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary); (root/"config").mkdir(); (root/"roms").mkdir()
            (root/"roms/baserom.us.z64").write_bytes(b"wrong")
            for sha,size in [("0"*40,5),(hashlib.sha1(b"wrong").hexdigest(),6)]:
                (root/"config/roms.json").write_text(json.dumps({"profiles":{"us":{"sha1":sha,"size_bytes":size}}}))
                with patch.object(private.rzip_archive,"normalize_rom",return_value=(b"wrong",None)), self.assertRaisesRegex(ValueError,"checksum-validated"):
                    private.validated_rom(root)


if __name__ == "__main__":
    unittest.main()
