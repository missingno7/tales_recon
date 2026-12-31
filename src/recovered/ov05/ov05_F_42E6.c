/* Declarations already used by canonical sources: candidate views, not provenance. */
extern unsigned int next_random_number();
extern int plane_course_segment_types[1][2];

recovered(delta, kind, p)
int delta;
char kind;
int *p;
{
    int i;
    unsigned int r;

    i = *p;
    *p = *p + delta;
    if (i == 0)
        i = 2;
    if (kind == 21) {
        for (; i < *p; i++) {
            if (plane_course_segment_types[i - 1][0] != 12 && plane_course_segment_types[i - 1][0] != 14)
                plane_course_segment_types[i][0] = 14;
            else
                plane_course_segment_types[i][0] = 12;
        }
    } else {
        for (; i < *p; i++) {
            if (plane_course_segment_types[i - 1][0] == 12) {
                plane_course_segment_types[i][0] = 13;
                continue;
            }
            plane_course_segment_types[i][0] = 0;
            r = next_random_number() % 100;
            if (plane_course_segment_types[i - 1][0] == 1)
                plane_course_segment_types[i][0] = 2;
            else if (plane_course_segment_types[i - 1][0] == 3)
                plane_course_segment_types[i][0] = 4;
            else if (plane_course_segment_types[i - 1][0] == 5)
                plane_course_segment_types[i][0] = 6;
            else if (plane_course_segment_types[i - 1][0] == 7)
                plane_course_segment_types[i][0] = 11;
            else if (plane_course_segment_types[i - 1][0] == 11)
                plane_course_segment_types[i][0] = 8;
            else if (plane_course_segment_types[i - 1][0] == 9)
                plane_course_segment_types[i][0] = 10;
            else if (kind == 7 && i < *p - 2 && next_random_number() % 100 < 95)
                plane_course_segment_types[i][0] = 7;
            else if (kind == 3 && i < *p - 2 && next_random_number() % 100 < 75)
                plane_course_segment_types[i][0] = 3;
            else if (kind == 1 && i < *p - 2 && next_random_number() % 100 < 75)
                plane_course_segment_types[i][0] = 1;
            else if (r < 80) {
                if (i < *p - 2 && kind == 20) {
                    r = next_random_number() % 5;
                    switch (r) {
                    case 0:
                        plane_course_segment_types[i][0] = 1;
                        break;
                    case 1:
                        plane_course_segment_types[i][0] = 3;
                        break;
                    case 2:
                        plane_course_segment_types[i][0] = 5;
                        break;
                    case 3:
                        plane_course_segment_types[i][0] = 7;
                        break;
                    case 4:
                        plane_course_segment_types[i][0] = 9;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}
