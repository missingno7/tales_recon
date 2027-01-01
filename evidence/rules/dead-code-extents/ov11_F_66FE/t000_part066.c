
F_h11_5F2A(left, right, top, bottom, x1, x2, y1, y2)
int left, right, top, bottom, x1, x2, y1, y2;
{
    return (F_h11_25D6(left, x1, right) || F_h11_25D6(left, x2, right)) &&
        (F_h11_25D6(top, y1, bottom) || F_h11_25D6(top, y2, bottom)) ? 1 : 0;
}
