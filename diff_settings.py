import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "tools"))
import project  # noqa: E402


def add_custom_arguments(parser):
    parser.add_argument(
        "--segment",
        default=None,
        help=f"Segment to diff: {', '.join(project.SEGMENTS)} (default game)",
    )
    parser.add_argument(
        "-n",
        "--no-make",
        action="store_true",
        help="Do not automatically run make before diffing",
    )


def apply(config, args):
    segment = None
    if args is not None:
        segment = getattr(args, "segment", None)
    if not segment:
        segment = os.environ.get("DIFF_SEGMENT") or "game"

    segment = segment.lower()
    if segment not in project.SEGMENTS:
        sys.exit(
            f"diff_settings: unknown segment '{segment}'. "
            f"Valid segments: {', '.join(project.SEGMENTS)}"
        )
    seg = project.SEGMENTS[segment]
    config["mapfile"] = seg.map
    config["myimg"] = seg.image
    config["baseimg"] = seg.base_image

    if args is not None and hasattr(args, "no_pager"):
        import shutil
        if not sys.stdout.isatty() or shutil.which("less") is None:
            args.no_pager = True

    config["arch"] = "mips"
    config["objdump_executable"] = "mips-linux-gnu-objdump"
    config["source_directories"] = ["src", "include"]
    config["map_format"] = "gnu"
    config["build_dir"] = "build"
    config["make_command"] = ["make", "-j4"]

    if args is not None and hasattr(args, "make"):
        args.make = not getattr(args, "no_make", False)


def map_build_target(make_target: str) -> str:
    return make_target


def watch_sources_for_target(make_target: str):
    return ["src", "include", "asm"]
