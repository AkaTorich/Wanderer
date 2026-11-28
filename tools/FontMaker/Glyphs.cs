using System.Collections.Generic;

// Every letter of Wanderer Panel: a plain upright sans, capitals 716 high, small letters 519, ascenders 716,
// descenders 210, round letters reaching a little past the lines. The drawing is the family's Glacier Sans
// (Code\Libraries\PluginDesign\GlacierSans), cut heavy: stems and bars are set in Shapes.cs.
namespace WandererFonts
{
    static class Glyphs
    {
        const double S = Shapes.Stem, B = Shapes.Bar;
        const double Cap = 716, X = 519, Desc = -210;

        static Glyph G (char c, int advance) { return new Glyph (c, advance); }

        public static IEnumerable<Glyph> All()
        {
            // ---- capitals
            yield return G ('A', 667).Diag (306, Cap, 52, 0).Diag (361, Cap, 615, 0).Rect (130, 196, 537, 196 + B);
            yield return G ('B', 667).Rect (76, 0, 76 + S, Cap).Rect (76, Cap - B, 390, Cap).Rect (76, 356, 410, 356 + B).Rect (76, 0, 410, B)
                                     .Band (390, 536, 200, 180, S, B, 90, -90).Band (410, 215, 214, 215, S, B, 90, -90);
            yield return G ('C', 722).Band (392, 358, 330, 370, S + 6, B + 4, 42, 318);
            yield return G ('D', 722).Rect (78, 0, 78 + S, Cap).Rect (78, Cap - B, 330, Cap).Rect (78, 0, 330, B)
                                     .Band (330, 358, 322, 358, S + 6, B, 90, -90);
            yield return G ('E', 667).Rect (78, 0, 78 + S, Cap).Rect (78, Cap - B, 600, Cap).Rect (78, 322, 560, 322 + B).Rect (78, 0, 615, B);
            yield return G ('F', 611).Rect (78, 0, 78 + S, Cap).Rect (78, Cap - B, 560, Cap).Rect (78, 322, 520, 322 + B);
            yield return G ('G', 778).Band (404, 358, 342, 370, S + 6, B + 4, 38, 352).Rect (656, 60, 656 + S, 362).Rect (410, 288, 742, 362);
            yield return G ('H', 722).Rect (80, 0, 80 + S, Cap).Rect (556, 0, 556 + S, Cap).Rect (80, 322, 642, 322 + B);
            yield return G ('I', 278).Rect (96, 0, 96 + S, Cap);
            yield return G ('J', 500).Rect (330, 190, 330 + S, Cap).Band (224, 200, 192, 212, S, B, 0, -172);
            yield return G ('K', 667).Rect (76, 0, 76 + S, Cap).Diag (590, Cap, 150, 240).Diag (318, 440, 628, 0);
            yield return G ('L', 556).Rect (76, 0, 76 + S, Cap).Rect (76, 0, 520, B);
            yield return G ('M', 833).Rect (76, 0, 76 + S, Cap).Rect (672, 0, 672 + S, Cap).Diag (119, Cap, 416, 0).Diag (715, Cap, 416, 0);
            yield return G ('N', 722).Rect (80, 0, 80 + S, Cap).Rect (556, 0, 556 + S, Cap).Diag (123, Cap, 599, 0);
            yield return G ('O', 778).Ring (389, 358, 340, 370, S + 6, B + 4);
            yield return G ('P', 667).Rect (78, 0, 78 + S, Cap).Rect (78, Cap - B, 380, Cap).Rect (78, 288, 380, 288 + B)
                                     .Band (380, 502, 232, 214, S, B, 90, -90);
            yield return G ('Q', 778).Ring (389, 358, 340, 370, S + 6, B + 4).Diag (480, 200, 712, -50);
            yield return G ('R', 722).Rect (78, 0, 78 + S, Cap).Rect (78, Cap - B, 390, Cap).Rect (78, 314, 390, 314 + B)
                                     .Band (390, 515, 240, 201, S, B, 90, -90).Diag (420, 340, 660, 0);
            yield return G ('S', 667).SShape (333, 728, -12, 255, 272, S, B);
            yield return G ('T', 611).Rect (262, 0, 262 + S, Cap).Rect (22, Cap - B, 590, Cap);
            yield return G ('U', 722).Rect (80, 236, 80 + S, Cap).Rect (556, 236, 556 + S, Cap).Band (361, 240, 281, 252, S, B + 4, 180, 360);
            yield return G ('V', 667).Diag (52, Cap, 333, 0).Diag (615, Cap, 333, 0);
            yield return G ('W', 944).Diag (36, Cap, 240, 0).Diag (472, Cap, 240, 0).Diag (472, Cap, 704, 0).Diag (908, Cap, 704, 0);
            yield return G ('X', 667).Diag (52, Cap, 615, 0).Diag (615, Cap, 52, 0);
            yield return G ('Y', 667).Diag (48, Cap, 333, 330).Diag (619, Cap, 333, 330).Rect (290, 0, 290 + S, 350);
            yield return G ('Z', 611).Rect (50, Cap - B, 565, Cap).Rect (34, 0, 580, B).Diag (540, Cap - 30, 74, 30);

            // ---- small letters
            yield return G ('a', 556).Rect (412, 0, 412 + S, 360).Band (271, 360, 227, 169, S, B - 4, 0, 158).Ring (255, 152, 205, 162, S, B - 4);
            yield return G ('b', 556).Rect (65, 0, 65 + S, Cap).Ring (300, 260, 226, 270, S, B);
            yield return G ('c', 500).Band (272, 260, 226, 270, S, B, 42, 318);
            yield return G ('d', 556).Rect (405, 0, 405 + S, Cap).Ring (256, 260, 226, 270, S, B);
            yield return G ('e', 556).Band (278, 260, 238, 270, S, B, 0, 332).Rect (56, 226, 516, 226 + B);
            yield return G ('f', 278).Rect (85, 0, 85 + S, 560).Band (250, 560, 165, 166, S, B - 4, 180, 62).Rect (14, X - B, 266, X);
            yield return G ('g', 556).Rect (405, -110, 405 + S, X).Ring (256, 270, 226, 260, S, B).Band (256, -110, 235, 110, S, B - 4, 0, -165);
            yield return G ('h', 556).Rect (65, 0, 65 + S, Cap).Band (290, 330, 226, 199, S, B - 4, 0, 165).Rect (430, 0, 430 + S, 330);
            yield return G ('i', 222).Rect (68, 0, 68 + S, X).Rect (68, 620, 68 + S, Cap);
            yield return G ('j', 222).Rect (68, -100, 68 + S, X).Band (40, -100, 114, 110, S, B - 4, 0, -150).Rect (68, 620, 68 + S, Cap);
            yield return G ('k', 500).Rect (65, 0, 65 + S, Cap).Diag (455, X, 140, 180).Diag (250, 300, 478, 0);
            yield return G ('l', 222).Rect (68, 0, 68 + S, Cap);
            yield return G ('m', 833).Rect (65, 0, 65 + S, X).Band (275, 330, 191, 199, S, B - 4, 0, 165).Rect (380, 0, 380 + S, 330)
                                     .Band (585, 330, 191, 199, S, B - 4, 0, 165).Rect (690, 0, 690 + S, 330);
            yield return G ('n', 556).Rect (65, 0, 65 + S, X).Band (290, 330, 226, 199, S, B - 4, 0, 165).Rect (430, 0, 430 + S, 330);
            yield return G ('o', 556).Ring (278, 260, 238, 270, S + 2, B);
            yield return G ('p', 556).Rect (65, Desc, 65 + S, X).Ring (300, 260, 226, 270, S, B);
            yield return G ('q', 556).Rect (405, Desc, 405 + S, X).Ring (256, 260, 226, 270, S, B);
            yield return G ('r', 333).Rect (65, 0, 65 + S, X).Band (270, 300, 190, 229, S, B - 6, 165, 72);
            yield return G ('s', 500).SShape (250, 529, -10, 196, 206, S - 4, B - 4);
            yield return G ('t', 278).Rect (85, 120, 85 + S, 660).Band (215, 120, 130, 130, S, B - 4, 180, 300).Rect (14, X - B, 266, X);
            yield return G ('u', 556).Rect (405, 0, 405 + S, X).Rect (65, 190, 65 + S, X).Band (278, 190, 213, 200, S, B - 4, 180, 345);
            yield return G ('v', 500).Diag (36, X, 250, 0).Diag (464, X, 250, 0);
            yield return G ('w', 722).Diag (20, X, 180, 0).Diag (361, X, 180, 0).Diag (361, X, 542, 0).Diag (702, X, 542, 0);
            yield return G ('x', 500).Diag (42, X, 458, 0).Diag (458, X, 42, 0);
            yield return G ('y', 500).Diag (36, X, 244, 6).Diag (464, X, 138, Desc);
            yield return G ('z', 500).Rect (40, X - B, 455, X).Rect (30, 0, 470, B).Diag (430, X - 40, 70, 34);

            // ---- figures: all 556 wide, 716 high
            yield return G ('0', 556).Ring (278, 358, 238, 370, S, B + 2);
            yield return G ('1', 556).Rect (262, 0, 262 + S, Cap).Diag (305, Cap, 100, 545, 80);
            yield return G ('2', 556).Band (278, 520, 222, 208, S, B, 162, -24).Diag (468, 470, 92, 50).Rect (46, 0, 516, B);
            yield return G ('3', 556).Band (278, 537, 202, 191, S, B, 152, -90).Rect (200, 346, 290, 424).Band (278, 207, 232, 219, S, B, 90, -152);
            yield return G ('4', 556).Rect (356, 0, 356 + S, Cap).Rect (30, 172, 530, 172 + B).Diag (390, Cap, 44, 200);
            yield return G ('5', 556).Rect (130, Cap - B, 482, Cap).Diag (154, Cap, 112, 330).Band (282, 232, 232, 244, S, B, 148, -152);
            yield return G ('6', 556).Ring (286, 232, 236, 244, S, B).Band (300, 360, 252, 368, S, B, 40, 200);
            yield return G ('7', 556).Rect (46, Cap - B, 516, Cap).Diag (498, Cap - 30, 190, 0);
            yield return G ('8', 556).Ring (278, 540, 200, 188, S - 4, B - 2).Ring (278, 200, 238, 212, S, B);
            yield return G ('9', 556).Ring (270, 484, 236, 244, S, B).Band (256, 356, 252, 368, S, B, 220, 380);

            // ---- signs
            yield return G (' ', 278);
            yield return G ('.', 278).Rect (96, 0, 96 + S, 100);
            yield return G (',', 278).Rect (96, 0, 96 + S, 100).Diag (165, 40, 100, -140, 62);
            yield return G (':', 278).Rect (96, 0, 96 + S, 100).Rect (96, X - 100, 96 + S, X);
            yield return G (';', 278).Rect (96, X - 100, 96 + S, X).Rect (96, 0, 96 + S, 100).Diag (165, 40, 100, -140, 62);
            yield return G ('\'', 191).Rect (55, 470, 136, Cap);
            yield return G ('"', 355).Rect (50, 470, 130, Cap).Rect (222, 470, 302, Cap);
            yield return G ('`', 333).Line (90, 720, 210, 590, 70);
            yield return G ('!', 278).Rect (96, 200, 96 + S, Cap).Rect (96, 0, 96 + S, 100);
            yield return G ('?', 556).Band (278, 525, 220, 203, S, B, 165, -60).Diag (372, 398, 278, 290).Rect (235, 190, 235 + S, 300).Rect (235, 0, 235 + S, 100);
            yield return G ('-', 333).Rect (45, 228, 290, 228 + B);
            yield return G ('+', 584).Rect (250, 120, 334, 550).Rect (70, 296, 514, 296 + B);
            yield return G ('/', 278).Diag (278, Cap, 0, -12, 70);
            yield return G ('\\', 278).Diag (0, Cap, 278, -12, 70);
            yield return G ('%', 889).Ring (210, 540, 160, 180, 70, 62).Ring (680, 176, 160, 180, 70, 62).Diag (690, Cap, 200, -12, 70);
            yield return G ('(', 333).Band (334, 250, 232, 500, 82, 40, 124, 236);
            yield return G (')', 333).Band (0, 250, 232, 500, 82, 40, 56, -56);
            yield return G ('[', 278).Rect (70, Desc, 152, Cap).Rect (70, Desc, 262, Desc + 70).Rect (70, Cap - 70, 262, Cap);
            yield return G (']', 278).Rect (126, Desc, 208, Cap).Rect (16, Desc, 208, Desc + 70).Rect (16, Cap - 70, 208, Cap);
            yield return G ('<', 584).Line (514, 560, 74, 335, 74, 0).Line (74, 335, 514, 110, 74, 0).Rect (60, 300, 110, 370);
            yield return G ('>', 584).Line (70, 560, 510, 335, 74, 0).Line (510, 335, 70, 110, 74, 0).Rect (474, 300, 524, 370);
            yield return G ('=', 584).Rect (70, 372, 514, 372 + B).Rect (70, 170, 514, 170 + B);
            yield return G ('_', 556).Rect (-10, -180, 566, -110);
            yield return G ('*', 389).Line (195, 705, 195, 455, 64).Line (88, 642, 302, 518, 64).Line (88, 518, 302, 642, 64);
            yield return G ('#', 556).Line (226, 705, 176, 0, 62).Line (420, 705, 370, 0, 62).Rect (52, 430, 520, 492).Rect (32, 220, 500, 282);
            yield return G ('$', 556).SShape (278, 700, 0, 212, 226, S - 4, B - 4).Rect (250, -90, 310, 790);
            yield return G ('&', 667).Ring (290, 565, 142, 152, 80, 70).Band (276, 204, 222, 214, S, B, 112, 335).Line (226, 440, 630, 0, 86).Rect (470, 230, 556, 330);
            yield return G ('@', 1015).Ring (480, 262, 162, 192, 70, 62).Rect (606, 70, 676, 460).Band (500, 250, 452, 462, 70, 62, 8, 322).Line (641, 100, 860, 60, 64);
            yield return G ('^', 469).Line (62, 400, 235, 716, 70, 0).Line (235, 716, 408, 400, 70, 0).Rect (190, 660, 280, 716);
            yield return G ('|', 260).Rect (95, Desc, 165, Cap);
            yield return G ('~', 584).Band (178, 296, 116, 72, 70, 62, 180, 0).Band (406, 296, 116, 72, 70, 62, 180, 360);
            yield return G ('°', 400).Ring (200, 598, 122, 122, 62, 62);
            yield return G ('×', 584).Line (110, 150, 474, 514, 70).Line (110, 514, 474, 150, 70);
            yield return G ('µ', 556).Rect (65, Desc, 65 + S, X).Rect (405, 0, 405 + S, X).Band (278, 190, 213, 200, S, B - 4, 180, 360);
            yield return G ('±', 584).Rect (250, 230, 334, 640).Rect (70, 398, 514, 398 + B).Rect (70, 100, 514, 100 + B);
            yield return G ('·', 278).Rect (96, 300, 96 + S, 400);
        }
    }
}
