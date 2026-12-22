/*
 * FUN_M44E70: builds the 12 x 8 block grid from the 60 x 40 map: for each 5 x 5 block sets bits 1/4/8/2 (north/south/west/east) where a passable cell borders the next block and Find_Cheapest_Grid_Path finds a path across the edge (0x10/0x40/0x80/0x20 where the edge is open at all), then opens each set move from the neighbour's side too.
 */
#include "MOM.H"
int tilexxx_emm_handle;
int figurex_emm_handle;
char g_M9488[2];
void far FUN_M44E70(unsigned char far *map, unsigned char far *grid)
{
    int by;
    int bx;
    int x5;
    int j;
    int i;
    int k;
    int c;
    int ni;
    int ei;
    int r;
    int found;
    int wc;
    int nj;
    int ej;
    unsigned char flags;
    unsigned char ns[7][5];
    unsigned char ew[5][7];
    char outx[16];
    char outy[16];
    register int y5;
    register int d;

    for (y5 = 0, by = 0; by < 8; y5 += 5, by++) {
        for (x5 = 0, bx = 0; bx < 12; x5 += 5, bx++) {
            flags = 0;
            if (by != 0) {
                if (*(map + y5 * 60 + x5) != 0xFF &&
                    (*(map + (y5 - 1) * 60 + x5) != 0xFF ||
                     *(map + (y5 - 1) * 60 + x5 + 1) != 0xFF))
                    flags = flags |1;
                for (c = x5 + 1; c < x5 + 4 && (flags & 1) == 0; c++) {
                    if (*(map + y5 * 60 + c) != 0xFF &&
                        (*(map + (y5 - 1) * 60 + c - 1) != 0xFF ||
                         *(map + (y5 - 1) * 60 + c) != 0xFF ||
                         *(map + (y5 - 1) * 60 + c + 1) != 0xFF))
                        flags = flags |1;
                }
                if (*(map + y5 * 60 + x5 + 4) != 0xFF && (flags & 1) == 0 &&
                    (*(map + (y5 - 1) * 60 + x5 + 4) != 0xFF ||
                     *(map + (y5 - 1) * 60 + x5 + 3) != 0xFF))
                    flags = flags |1;
                if (flags & 1) flags = flags |0x10;
                found = 0;
                for (r = 0; r < 7; r++)
                    for (d = 0; d < 5; d++)
                        ns[r][d] = *(map + (y5 + r - 1) * 60 + x5 + d);
                if (by == 7)
                    for (d = 0; d < 5; d++) ns[6][d] = 0xFF;
                for (ni = 0; ni < 5 && found == 0; ni++)
                    for (nj = 0; nj < 5 && found == 0; nj++)
                        found += Find_Cheapest_Grid_Path(ni, 4, nj, 0, 5, 7, (unsigned char *)ns, outx, outy);
                if (found == 0) flags = flags & ~1;
            }
            if (by != 7) {
                if (*(map + (y5 + 4) * 60 + x5) != 0xFF &&
                    (*(map + (y5 + 5) * 60 + x5) != 0xFF ||
                     *(map + (y5 + 5) * 60 + x5 + 1) != 0xFF))
                    flags = flags |4;
                for (c = x5 + 1; c < x5 + 4 && (flags & 4) == 0; c++) {
                    if (*(map + (y5 + 4) * 60 + c) != 0xFF &&
                        (*(map + (y5 + 5) * 60 + c - 1) != 0xFF ||
                         *(map + (y5 + 5) * 60 + c) != 0xFF ||
                         *(map + (y5 + 5) * 60 + c + 1) != 0xFF))
                        flags = flags |4;
                }
                if (*(map + (y5 + 4) * 60 + x5 + 4) != 0xFF && (flags & 4) == 0 &&
                    (*(map + (y5 + 5) * 60 + x5 + 4) != 0xFF ||
                     *(map + (y5 + 5) * 60 + x5 + 3) != 0xFF))
                    flags = flags |4;
                if (flags & 4) flags = flags |0x40;
                found = 0;
                for (r = 0; r < 7; r++)
                    for (d = 0; d < 5; d++)
                        ns[r][d] = *(map + (y5 + r - 1) * 60 + x5 + d);
                if (by == 0)
                    for (d = 0; d < 5; d++) ns[0][d] = 0xFF;
                for (ni = 0; ni < 5 && found == 0; ni++)
                    for (nj = 0; nj < 5 && found == 0; nj++)
                        found += Find_Cheapest_Grid_Path(ni, 2, nj, 6, 5, 7, (unsigned char *)ns, outx, outy);
                if (found == 0) flags = flags & ~4;
            }
            wc = x5 - 1;
            if (wc < 0) wc += 60;
            if (*(map + y5 * 60 + x5) != 0xFF &&
                (*(map + y5 * 60 + wc) != 0xFF ||
                 *(map + (y5 + 1) * 60 + wc) != 0xFF))
                flags = flags |8;
            for (k = y5 + 1; k < y5 + 4 && (flags & 8) == 0; k++) {
                if (*(map + k * 60 + x5) != 0xFF &&
                    (*(map + (k - 1) * 60 + wc) != 0xFF ||
                     *(map + k * 60 + wc) != 0xFF ||
                     *(map + (k + 1) * 60 + wc) != 0xFF))
                    flags = flags |8;
            }
            if (*(map + (y5 + 4) * 60 + x5) != 0xFF && (flags & 8) == 0 &&
                (*(map + (y5 + 4) * 60 + wc) != 0xFF ||
                 *(map + (y5 + 3) * 60 + wc) != 0xFF))
                flags = flags |8;
            if (flags & 8) flags = flags |0x80;
            found = 0;
            for (r = 0; r < 5; r++)
                for (d = 0; d < 7; d++)
                    ew[r][d] = *(map + (y5 + r) * 60 + x5 + d - 1);
            if (bx == 0)
                for (r = 0; r < 5; r++)
                    ew[r][0] = *(map + (y5 + r) * 60 + x5 + 59);
            for (ei = 0; ei < 5 && found == 0; ei++)
                for (ej = 0; ej < 5 && found == 0; ej++)
                    found += Find_Cheapest_Grid_Path(4, ei, 0, ej, 7, 5, (unsigned char *)ew, outx, outy);
            if (found == 0) flags = flags & ~8;
            wc = x5 + 1;
            if (wc >= 60) wc -= 60;
            if (*(map + y5 * 60 + x5) != 0xFF &&
                (*(map + y5 * 60 + wc) != 0xFF ||
                 *(map + (y5 + 1) * 60 + wc) != 0xFF))
                flags = flags |2;
            for (k = y5 + 1; k < y5 + 4 && (flags & 2) == 0; k++) {
                if (*(map + k * 60 + x5) != 0xFF &&
                    (*(map + (k - 1) * 60 + wc) != 0xFF ||
                     *(map + k * 60 + wc) != 0xFF ||
                     *(map + (k + 1) * 60 + wc) != 0xFF))
                    flags = flags |2;
            }
            if (*(map + (y5 + 4) * 60 + x5) != 0xFF && (flags & 2) == 0 &&
                (*(map + (y5 + 4) * 60 + wc) != 0xFF ||
                 *(map + (y5 + 3) * 60 + wc) != 0xFF))
                flags = flags |2;
            if (flags & 2) flags = flags |0x20;
            found = 0;
            for (r = 0; r < 5; r++)
                for (d = 0; d < 7; d++)
                    ew[r][d] = *(map + (y5 + r) * 60 + x5 + d - 1);
            if (bx == 11)
                for (r = 0; r < 5; r++)
                    ew[r][6] = *(map + (y5 + r) * 60);
            for (ei = 0; ei < 5 && found == 0; ei++)
                for (ej = 0; ej < 5 && found == 0; ej++)
                    found += Find_Cheapest_Grid_Path(2, ei, 6, ej, 7, 5, (unsigned char *)ew, outx, outy);
            if (found == 0) flags = flags & ~2;
            *(grid + by * 12 + bx) = flags;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 12; j++) {
            if ((*(grid + i * 12 + j) & 1) && i != 0)
                *(grid + (i - 1) * 12 + j) = *(grid + (i - 1) * 12 + j) | 4;
            if ((*(grid + i * 12 + j) & 4) && i < 7)
                *(grid + (i + 1) * 12 + j) = *(grid + (i + 1) * 12 + j) | 1;
            if ((*(grid + i * 12 + j) & 8) && j != 0)
                *(grid + i * 12 + j - 1) = *(grid + i * 12 + j - 1) | 2;
            if ((*(grid + i * 12 + j) & 2) && i < 11)
                *(grid + i * 12 + j + 1) = *(grid + i * 12 + j + 1) | 8;
        }
    }
}
