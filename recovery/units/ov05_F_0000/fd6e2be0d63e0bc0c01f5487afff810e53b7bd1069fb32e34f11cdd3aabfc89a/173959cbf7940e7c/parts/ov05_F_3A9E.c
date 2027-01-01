
/* A plane too slow to fly sinks over its nearer side. */
F_h05_3A9E(heading)
int heading;
{
    if (heading > 0 && heading < 4)
        --heading;
    else if (heading == 0)
        heading = 15;
    else if (heading > 13 && heading <= 15)
        --heading;
    else if (heading >= 5 && heading <= 10)
        ++heading;
    return heading;
}
