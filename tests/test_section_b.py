import os
import subprocess
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


class SectionBTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp_dir = tempfile.TemporaryDirectory()
        exe_name = "simulator_test.exe" if os.name == "nt" else "simulator_test"
        cls.exe = os.path.join(cls.temp_dir.name, exe_name)

        subprocess.run(
            ["g++", "-std=c++11", "main.cpp", "-o", cls.exe],
            cwd=ROOT,
            check=True,
            capture_output=True,
            text=True
        )

    @classmethod
    def tearDownClass(cls):
        cls.temp_dir.cleanup()

    def run_simulator(self, commands):
        return subprocess.run(
            [self.exe],
            input=commands,
            cwd=ROOT,
            capture_output=True,
            text=True
        )

    def test_01_prompt_shows_home_as_tilde(self):
        result = self.run_simulator("exit\n")
        self.assertIn("kimia@linux-sim:~$", result.stdout)

    def test_02_pwd_prints_home_path(self):
        result = self.run_simulator("pwd\nexit\n")
        self.assertIn("/home/kimia", result.stdout)

    def test_03_cd_changes_directory(self):
        result = self.run_simulator("cd lab\npwd\nexit\n")
        self.assertIn("/home/kimia/lab", result.stdout)
        self.assertIn("kimia@linux-sim:~/lab$", result.stdout)

    def test_04_ls_star_wildcard(self):
        result = self.run_simulator("cd lab\nls *.txt\nexit\n")
        for name in ("Zed.txt", "a.txt", "b.txt", "name01.txt", "notes.txt"):
            self.assertIn(name, result.stdout)
        self.assertEqual(result.stderr, "")

    def test_05_ls_character_class(self):
        result = self.run_simulator("cd lab\nls [ab]*.txt\nexit\n")
        self.assertIn("a.txt", result.stdout)
        self.assertIn("b.txt", result.stdout)
        self.assertNotIn("Zed.txt\n", result.stdout)

    def test_06_ls_negated_character_class(self):
        result = self.run_simulator("cd lab\nls [!a]*.txt\nexit\n")
        self.assertIn("b.txt", result.stdout)
        self.assertIn("Zed.txt", result.stdout)
        self.assertNotIn("\na.txt\n", result.stdout)

    def test_07_ls_question_mark_wildcard(self):
        result = self.run_simulator("cd lab\nls name??.py\nexit\n")
        self.assertIn("name02.py", result.stdout)
        self.assertIn("nameab.py", result.stdout)

    def test_08_unknown_command_goes_to_error_stream(self):
        result = self.run_simulator("unknown_command\nexit\n")
        self.assertIn("bash: unknown_command: command not found", result.stderr)
        self.assertNotIn("command not found", result.stdout)

    def test_09_invalid_pwd_arguments_go_to_error_stream(self):
        result = self.run_simulator("pwd extra\nexit\n")
        self.assertIn("pwd: too many arguments", result.stderr)

    def test_10_mv_renames_file(self):
        result = self.run_simulator("cd lab\nmv a.txt renamed.txt\nls renamed.txt\nexit\n")
        self.assertIn("renamed.txt", result.stdout)
        self.assertEqual(result.stderr, "")

    def test_11_mv_moves_file_into_directory(self):
        result = self.run_simulator("cd lab\nmv a.txt src\nls src\nexit\n")
        self.assertIn("a.txt", result.stdout)
        self.assertIn("x.py", result.stdout)
        self.assertEqual(result.stderr, "")

    def test_12_mv_overwrites_existing_file(self):
        result = self.run_simulator("cd lab\nmv b.txt a.txt\nls b.txt\nexit\n")
        self.assertIn("No such file or directory", result.stderr)

    def test_13_mv_verbose_option(self):
        result = self.run_simulator("cd lab\nmv -v a.txt renamed.txt\nexit\n")
        self.assertIn("renamed 'a.txt' -> 'renamed.txt'", result.stdout)

    def test_14_nano_saves_file(self):
        result = self.run_simulator("cd lab\nnano created.txt\nhello\n:wq\nfile created.txt\nexit\n")
        self.assertIn("created.txt: ASCII text", result.stdout)
        self.assertEqual(result.stderr, "")

    def test_15_nano_quit_does_not_save(self):
        result = self.run_simulator("cd lab\nnano cancelled.txt\nhello\n:q\nfile cancelled.txt\nexit\n")
        self.assertIn("No such file or directory", result.stderr)

    def test_16_big_dash_tree_lists_directory_structure(self):
        result = self.run_simulator("cd lab\nBigDashTree\nexit\n")
        self.assertIn("|-- src/", result.stdout)
        self.assertIn("|   |-- x.py", result.stdout)
    def test_17_big_dash_color_displays_colored_tree(self):
        result = self.run_simulator("cd lab\nBigDashColor\nexit\n")

        # Check directory structure
        self.assertIn("src/", result.stdout)
        self.assertIn(".hidden", result.stdout)
        self.assertIn("ad12.py", result.stdout)

        # Check ANSI color codes
        self.assertIn("\033[34m", result.stdout)  # Blue
        self.assertIn("\033[33m", result.stdout)  # Yellow
        self.assertIn("\033[32m", result.stdout)  # Green

        self.assertEqual(result.stderr, "")

if __name__ == "__main__":
    unittest.main(verbosity=2)
