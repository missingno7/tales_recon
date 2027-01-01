extern int F_h00_57D2();

/* The nearer the finish, the higher the echo. */
F_h10_1F90(distance)
int distance;
{
    if (distance < 2)
        F_h00_57D2(81);
    else if (distance < 4)
        F_h00_57D2(80);
    else if (distance < 6)
        F_h00_57D2(79);
    else
        F_h00_57D2(78);
}
