struct FlightObject {
    unsigned char segment;
    char unused;
    int x, y;
    char timer, unused_too;
    int width, height;
    char type, state;
};

F_h05_5BBC(segment, y, type, state, width, height, object, count)
char segment, type, state;
int y, width, height;
struct FlightObject *object;
int *count;
{
    object->segment = segment;
    object->y = y;
    object->type = type;
    object->state = state;
    object->width = width;
    object->height = height;
    *count = *count + 1;
}
