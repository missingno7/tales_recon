
F_h11_25D6(low, value, high)
int low, value, high;
{
    return value >= low && value <= high;
}


F_h11_25F8(left, top, x, y, right, bottom)
int left, top, x, y, right, bottom;
{
    return F_h11_25D6(left, x, right) && F_h11_25D6(top, y, bottom);
}
