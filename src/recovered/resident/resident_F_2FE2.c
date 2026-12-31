/* One-factor change from v2: the assignment from the 8A06 stub is the tested
   expression, so the null test reads the value still held in d0 instead of
   reloading it from the pointer register. */
extern long RemTail();
extern int free_named_list_node();

recovered(arg)
char *arg;
{
	register char *p;

	for (;;) {
		if ((p = (char *)RemTail(arg)) == 0)
			break;
		free_named_list_node(p);
	}
}
