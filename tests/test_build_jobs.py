from __future__ import annotations

import os
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
from build_jobs import job_count


class BuildJobsTests(unittest.TestCase):
    def test_default_override_and_validation(self):
        with patch.dict(os.environ, clear=True):
            self.assertEqual(job_count(), 4)
        for value, expected in (('', 4), ('1', 1), ('12', 12)):
            with self.subTest(value=value), patch.dict(os.environ, CONKER_JOBS=value):
                self.assertEqual(job_count(), expected)
        for value in ('0', '-1', '01', '1.5', ' 1', '1\n', 'all', '١'):
            with self.subTest(value=value), patch.dict(os.environ, CONKER_JOBS=value):
                with self.assertRaisesRegex(ValueError, 'positive integer'):
                    job_count()
                self.assertEqual(job_count('2'), 2)


if __name__ == '__main__':
    unittest.main()
