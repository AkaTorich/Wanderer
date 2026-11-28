using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Text;
using System.IO;

// The fonts of Wanderer's window, drawn here:
//   WandererPanel.ttf    the heavy sans of the panel's lettering
//   WandererDisplay.ttf  the dot letters of the display
// Usage: FontMaker.exe <output folder>   -> the two .ttf files and preview.png there
namespace WandererFonts
{
    static class Program
    {
        static int Main (string[] args)
        {
            var folder = args.Length > 0 ? args[0] : Directory.GetCurrentDirectory();
            Directory.CreateDirectory (folder);

            var panel = new TrueType { Family = "Wanderer Panel", Style = "Regular" };
            panel.Glyphs.Add (NotDef (556, 716));
            foreach (var g in Glyphs.All())
            {
                var outline = new TrueType.Outline { Advance = g.Advance + 36 };     // a heavy letter needs more room
                foreach (var shape in g.Filled)
                    outline.Contours.Add (Shift (Shapes.Place (shape, false), 18));
                foreach (var shape in g.Holes)
                    outline.Contours.Add (Shift (Shapes.Place (shape, true), 18));
                panel.CharToGlyph[g.Char] = panel.Glyphs.Count;
                panel.Glyphs.Add (outline);
            }
            var panelFile = Path.Combine (folder, "WandererPanel.ttf");
            File.WriteAllBytes (panelFile, panel.Build());
            Console.WriteLine ("written " + panelFile + " (" + panel.Glyphs.Count + " glyphs)");

            var display = new TrueType { Family = "Wanderer Display", Style = "Regular",
                                         Ascent = 7 * DotMatrix.Step + 40, Descent = DotMatrix.Step, CapHeight = 7 * DotMatrix.Step };
            display.Glyphs.Add (NotDef (DotMatrix.Advance, 7 * DotMatrix.Step));
            foreach (var pair in DotMatrix.All())
            {
                display.CharToGlyph[pair.Key] = display.Glyphs.Count;
                display.Glyphs.Add (pair.Value);
            }
            var displayFile = Path.Combine (folder, "WandererDisplay.ttf");
            File.WriteAllBytes (displayFile, display.Build());
            Console.WriteLine ("written " + displayFile + " (" + display.Glyphs.Count + " glyphs)");

            Preview (panelFile, displayFile, Path.Combine (folder, "preview.png"));
            return 0;
        }

        static List<int[]> Shift (List<int[]> contour, int dx)
        {
            foreach (var p in contour)
                p[0] += dx;
            return contour;
        }

        // .notdef: an empty box
        static TrueType.Outline NotDef (int advance, int height)
        {
            var o = new TrueType.Outline { Advance = advance };
            int x0 = 60, x1 = advance - 60, y0 = 0, y1 = height, t = 60;
            o.Contours.Add (new List<int[]> { new[] { x0, y0 }, new[] { x0, y1 }, new[] { x1, y1 }, new[] { x1, y0 } });
            o.Contours.Add (new List<int[]> { new[] { x0 + t, y0 + t }, new[] { x1 - t, y0 + t }, new[] { x1 - t, y1 - t }, new[] { x0 + t, y1 - t } });
            return o;
        }

        // The panel lettering lit on black and the display's letters on its blue ground
        static void Preview (string panelFile, string displayFile, string image)
        {
            var fonts = new PrivateFontCollection();
            fonts.AddFontFile (panelFile);
            var dots = new PrivateFontCollection();
            dots.AddFontFile (displayFile);
            using (var bmp = new Bitmap (1400, 760))
            using (var g = Graphics.FromImage (bmp))
            {
                g.SmoothingMode = SmoothingMode.AntiAlias;
                g.TextRenderingHint = TextRenderingHint.AntiAlias;
                g.Clear (Color.FromArgb (8, 9, 12));
                using (var big = new Font (fonts.Families[0], 54f, FontStyle.Regular, GraphicsUnit.Pixel))
                using (var mid = new Font (fonts.Families[0], 22f, FontStyle.Regular, GraphicsUnit.Pixel))
                using (var small = new Font (fonts.Families[0], 11f, FontStyle.Regular, GraphicsUnit.Pixel))
                using (var ink = new SolidBrush (Color.FromArgb (0xcf, 0xe6, 0xff)))
                {
                    g.DrawString ("WANDERER", big, ink, 24, 16);
                    g.DrawString ("ABCDEFGHIJKLMNOPQRSTUVWXYZ", big, ink, 24, 92);
                    g.DrawString ("0123456789 .,:;'/+-()&#%", big, ink, 24, 168);
                    g.DrawString ("OSCILLATORS  MIXER  FILTERS  ENVELOPES  OUTPUT  MODULATION BUSSES", mid, ink, 24, 256);
                    g.DrawString ("CUTOFF  SPACING  RESONANCE  KB CONT. AMNT  ATTACK  DECAY  SUSTAIN  RELEASE  32' 16' 8' 4' 2' 1'  1-2 SYNC  3-1 FM",
                                  small, ink, 24, 300);
                }
                using (var back = new SolidBrush (Color.FromArgb (0x1a, 0x43, 0xdd)))
                    g.FillRectangle (back, 24, 340, 1352, 396);
                using (var big = new Font (dots.Families[0], 44f, FontStyle.Regular, GraphicsUnit.Pixel))
                using (var small = new Font (dots.Families[0], 20f, FontStyle.Regular, GraphicsUnit.Pixel))
                using (var ink = new SolidBrush (Color.FromArgb (0xee, 0xf5, 0xff)))
                {
                    g.DrawString ("ABCDEFGHIJKLMNOPQRSTUVWXYZ", big, ink, 40, 352);
                    g.DrawString ("abcdefghijklmnopqrstuvwxyz", big, ink, 40, 412);
                    g.DrawString ("0123456789 !\"#$%&'()*+,-./", big, ink, 40, 472);
                    g.DrawString (":;<=>?@[\\]^_`{|}~", big, ink, 40, 532);
                    g.DrawString ("PRESET 001   edited", small, ink, 40, 606);
                    g.DrawString ("1.1 Compare to Preset", small, ink, 40, 634);
                    g.DrawString ("Stored: 1.76 kHz", small, ink, 40, 662);
                    g.DrawString ("New:    928 Hz", small, ink, 40, 690);
                }
                bmp.Save (image, System.Drawing.Imaging.ImageFormat.Png);
            }
        }
    }
}
