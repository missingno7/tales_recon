
F_h11_262E(left, top, right, bottom, other_left, other_top, other_right, other_bottom)
int left, top, right, bottom, other_left, other_top, other_right, other_bottom;
{
    return other_right >= left && other_left <= right && other_bottom >= top && other_top <= bottom;
}
