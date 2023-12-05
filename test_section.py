import subprocess
import unittest
from pathlib import Path


def run(section, width):
    return subprocess.run(
        ["./skyline-sweep", str(width)],
        input=section,
        text=True,
        capture_output=True,
        check=False,
    )


class Section(unittest.TestCase):
    def test_strip(self):
        plan = Path("terrace.txt").read_text()
        result = run(plan, 8)
        self.assertEqual(result.returncode, 0)
        self.assertIn("strip [9, 17] at 4 m   mean 322.5 minutes", result.stderr)
        self.assertIn("9,15,4,330", result.stdout)
        self.assertEqual(run(plan, 19).returncode, 1)

    def test_fractional(self):
        result = run("roof -3 -2 5\nroof -2 1 4\nwest 2 3 35", 1)
        self.assertIn("-2,-0.5,4,0\n-0.5,1,4,35", result.stdout)

    def test_failed_inputs(self):
        for raw in [
            "roof 1 2 3",
            "roof 1 2 3\neast 0 1 10",
            "roof 0 1 1\neast 1 1 1 junk",
            "roof 2 -1 3\nwest 1 1 5",
        ]:
            self.assertEqual(run(raw, 1).returncode, 2)


if __name__ == "__main__":
    unittest.main()
