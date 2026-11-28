using System;
using System.Collections.Generic;

// The pieces a Glacier Sans letter is built from, in font units (1000 to the em, y up, baseline at 0):
// rectangles for stems and bars, slanted stems with level ends, straight strokes, and curves as a band between two
// ellipses (thick at the sides, thinner at the top and bottom, as a pen held flat draws them).
// The pieces overlap; the font fills them as one (non-zero winding).
namespace WandererFonts
{
    class Glyph
    {
        public char Char;
        public int Advance;
        public readonly List<List<double[]>> Filled = new List<List<double[]>>();
        public readonly List<List<double[]>> Holes = new List<List<double[]>>();

        public Glyph (char c, int advance) { Char = c; Advance = advance; }

        // A stem or bar between its edges
        public Glyph Rect (double x0, double y0, double x1, double y1)
        {
            Filled.Add (new List<double[]> { new[] { x0, y0 }, new[] { x0, y1 }, new[] { x1, y1 }, new[] { x1, y0 } });
            return this;
        }

        // A slanted stem from its top middle to its bottom middle, both ends level; `w` across the stroke
        public Glyph Diag (double xTop, double yTop, double xBottom, double yBottom, double w = Shapes.Stem)
        {
            double dx = xTop - xBottom, dy = yTop - yBottom, t = w * Math.Sqrt (dx * dx + dy * dy) / dy;
            Filled.Add (new List<double[]> { new[] { xTop - t / 2, yTop }, new[] { xTop + t / 2, yTop },
                                             new[] { xBottom + t / 2, yBottom }, new[] { xBottom - t / 2, yBottom } });
            return this;
        }

        // A straight stroke `w` thick, its ends square to it, each end carried on by `extend`
        public Glyph Line (double x0, double y0, double x1, double y1, double w, double extend = 0)
        {
            double dx = x1 - x0, dy = y1 - y0, len = Math.Sqrt (dx * dx + dy * dy);
            double ux = dx / len, uy = dy / len, nx = -uy * w / 2, ny = ux * w / 2;
            x0 -= ux * extend; y0 -= uy * extend; x1 += ux * extend; y1 += uy * extend;
            Filled.Add (new List<double[]> { new[] { x0 + nx, y0 + ny }, new[] { x1 + nx, y1 + ny },
                                             new[] { x1 - nx, y1 - ny }, new[] { x0 - nx, y0 - ny } });
            return this;
        }

        // A curve: the band between the ellipse (rx, ry) round (cx, cy) and the one `wx` narrower at the sides and
        // `wy` lower at the top and bottom, from angle a0 to a1 (degrees, 0 = right, 90 = up; a1 < a0 runs clockwise)
        public Glyph Band (double cx, double cy, double rx, double ry, double wx, double wy, double a0, double a1)
        {
            var outer = Shapes.Arc (cx, cy, rx, ry, a0, a1);
            var inner = Shapes.Arc (cx, cy, rx - wx, ry - wy, a1, a0);
            outer.AddRange (inner);
            Filled.Add (outer);
            return this;
        }

        // A closed ring (o, O, 0)
        public Glyph Ring (double cx, double cy, double rx, double ry, double wx = Shapes.Stem, double wy = Shapes.Bar)
        {
            var outer = Shapes.Arc (cx, cy, rx, ry, 0, 360);
            outer.RemoveAt (outer.Count - 1);
            var inner = Shapes.Arc (cx, cy, rx - wx, ry - wy, 0, 360);
            inner.RemoveAt (inner.Count - 1);
            Filled.Add (outer);
            Holes.Add (inner);
            return this;
        }

        // An S: two bowls joined at a level spine; the top ends at aTop, the bottom at aBottom
        public Glyph SShape (double cx, double top, double bottom, double rxTop, double rxBottom, double wx, double wy,
                             double aTop = 28, double aBottom = -152, double split = 0.53)
        {
            double spine = bottom + (top - bottom) * split;
            double ryU = (top - (spine - wy / 2)) / 2, cyU = top - ryU;
            double ryL = (spine + wy / 2 - bottom) / 2, cyL = bottom + ryL;
            Band (cx, cyU, rxTop, ryU, wx, wy, aTop, 270);
            Band (cx, cyL, rxBottom, ryL, wx, wy, 90, aBottom);
            return this;
        }
    }

    static class Shapes
    {
        // Wanderer Panel is the heavy cut of this drawing: the lettering of an instrument panel
        public const double Stem = 116;  // a stem's width
        public const double Bar = 100;   // a bar's height (a little thinner, as in a written letter)

        public static List<double[]> Arc (double cx, double cy, double rx, double ry, double a0, double a1)
        {
            int steps = Math.Max (6, (int) Math.Ceiling (Math.Abs (a1 - a0) / 4.0));
            var points = new List<double[]>();
            for (int i = 0; i <= steps; ++i)
            {
                double a = (a0 + (a1 - a0) * i / steps) * Math.PI / 180.0;
                points.Add (new[] { cx + rx * Math.Cos (a), cy + ry * Math.Sin (a) });
            }
            return points;
        }

        // Rounded to font units, filled outlines clockwise and holes anticlockwise (TrueType's rule)
        public static List<int[]> Place (List<double[]> shape, bool hole)
        {
            var points = new List<int[]>();
            foreach (var p in shape)
            {
                var q = new[] { (int) Math.Round (p[0]), (int) Math.Round (p[1]) };
                if (points.Count == 0 || points[points.Count - 1][0] != q[0] || points[points.Count - 1][1] != q[1])
                    points.Add (q);
            }
            if (points.Count > 1 && points[0][0] == points[points.Count - 1][0] && points[0][1] == points[points.Count - 1][1])
                points.RemoveAt (points.Count - 1);
            double area = 0;
            for (int i = 0; i < points.Count; ++i)
            {
                var a = points[i];
                var b = points[(i + 1) % points.Count];
                area += (double) a[0] * b[1] - (double) b[0] * a[1];
            }
            if ((area > 0) != hole)
                points.Reverse();
            return points;
        }
    }
}
