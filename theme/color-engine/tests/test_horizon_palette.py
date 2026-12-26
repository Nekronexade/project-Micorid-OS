import importlib.util, json, unittest
from contextlib import redirect_stdout
from io import StringIO
from unittest.mock import patch
from pathlib import Path
MODULE=Path(__file__).resolve().parents[1]/"horizon_palette.py"
spec=importlib.util.spec_from_file_location("horizon_palette",MODULE)
engine=importlib.util.module_from_spec(spec); spec.loader.exec_module(engine)
class PaletteTests(unittest.TestCase):
    def test_palette_has_semantic_roles(self):
        p=engine.derive_palette("#55D8C8")
        for role in ("canvas","surface","raised","text","accent","accent_hover","accent_pressed","on_accent","positive","caution","negative","information"):
            self.assertRegex(p[role],r"^#[0-9A-F]{6}$")
    def test_invalid_manual_colour_is_rejected(self):
        with self.assertRaises(ValueError): engine.rgb("teal")
    def test_accent_foreground_has_readable_contrast(self):
        p=engine.derive_palette("#D9A675")
        self.assertGreaterEqual(engine.contrast(engine.rgb(p["accent"]),engine.rgb(p["on_accent"])),4.5)
    def test_presets_cli_exports_the_engine_presets(self):
        output = StringIO()
        with redirect_stdout(output):
            self.assertEqual(engine.main(["presets"]), 0)
        self.assertEqual(json.loads(output.getvalue()), engine.PRESETS)

    def test_presets_are_valid(self):
        for value in engine.PRESETS.values(): self.assertEqual(len(engine.rgb(value)),3)
    def test_explicit_wallpaper_preview_works_in_default_mode(self):
        with patch.object(engine, "extract_wallpaper_accent", return_value="#55D8C8") as extract:
            palette = engine.palette_for({"mode": "default"}, wallpaper=Path("/tmp/preview-wallpaper.png"))
        extract.assert_called_once()
        self.assertEqual(palette["accent"], engine.derive_palette("#55D8C8")["accent"])
    def test_wallpaper_hook_never_overrides_manual_or_default_modes(self):
        self.assertFalse(engine.wallpaper_update_allowed({"mode":"manual","auto_update":True}))
        self.assertFalse(engine.wallpaper_update_allowed({"mode":"default","auto_update":True}))
        self.assertFalse(engine.wallpaper_update_allowed({"mode":"wallpaper","auto_update":False}))
        self.assertTrue(engine.wallpaper_update_allowed({"mode":"wallpaper","auto_update":True}))
    def test_apply_palette_uses_positional_scheme_argument(self):
        palette = engine.derive_palette("#55D8C8")
        with patch.object(engine, "write_scheme", return_value=Path("/tmp/Micorid-Horizon-User.colors")), \
             patch.object(engine.shutil, "which", return_value="/usr/bin/plasma-apply-colorscheme"), \
             patch.object(engine.subprocess, "run") as run:
            run.return_value.returncode = 0
            engine.apply_palette(palette)
        run.assert_called_once_with(
            ["/usr/bin/plasma-apply-colorscheme", engine.SCHEME_NAME],
            capture_output=True,
            text=True,
            check=False,
        )

    def test_scheme_template_is_transformed(self):
        source=Path(__file__).resolve().parents[2]/"source/color-schemes/Micorid-Horizon-Dark.colors"
        rendered=engine.make_scheme(engine.derive_palette("#4E91C4"),source)
        self.assertIn("[Colors:Window]",rendered)
        self.assertIn("ColorScheme=Micorid-Horizon-User",rendered)
        self.assertIn("Name=Micorid Horizon User Palette",rendered)
        selected=engine.rgb(engine.derive_palette("#4E91C4")["accent"])
        selection_section=rendered.split("[Colors:Selection]",1)[1].split("[",1)[0]
        self.assertIn("BackgroundNormal="+",".join(map(str,selected)),selection_section)
if __name__=="__main__": unittest.main()
