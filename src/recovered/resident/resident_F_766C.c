/* SDK-derived complete mixed startup experiment; original provider/TU unknown. */
#include <fcntl.h>
#include <exec/alerts.h>
#include <exec/memory.h>
#include <libraries/dosextens.h>
#include <workbench/startup.h>
#include <functions.h>
extern long G_h01_B39E;
extern long G_h01_B3AA;
extern int G_h01_B3AE;
extern int G_h01_B3B8;
extern int G_h01_B3BA;
extern char ** G_h01_B3B4;
extern char * G_h01_B3BC;
extern struct WBStartup * G_h01_B3B0;
extern struct _dev * G_h01_B3A6;
extern short G_h01_2EB0;
extern int close_streams_and_exit();
extern int run_game_session();
recovered(alen, aptr)
long alen;
char *aptr;
{
	register struct Process *pp;
	long F_h00_8964();
	void *_OpenLibrary();
	long GetMsg(), F_h00_892A();
	long F_h00_86C0(), F_h00_86EE(), F_h00_86E0();

#ifdef DETACH
	void do_detach();

	do_detach(&alen, &aptr);
#endif

	if ((G_h01_B3A6 = (struct _dev *)F_h00_892A(G_h01_2EB0*(long)sizeof(struct _dev),
													MEMF_CLEAR)) == 0) {
		Alert(AG_NoMemory, 0L);
#asm
		move.l	_G_h01_B39E,sp		;get back original stack pointer
		rts						;and close_streams_and_exit
#endasm
	}

	G_h01_B3A6[0].mode = O_RDONLY;
	G_h01_B3A6[1].mode = G_h01_B3A6[2].mode = O_WRONLY;

	G_h01_B3AA = G_h01_B39E - *((long *)G_h01_B39E+1) + 8;
	*(long *)G_h01_B3AA = 0x4d414e58L;

	pp = (struct Process *)F_h00_8964(0L);
#ifdef DETACH
	if (alen) {
#else
	if (pp->pr_CLI) {
#endif
		F_h00_77A4(pp, alen, aptr);
		G_h01_B3AE = 1;
#ifndef DETACH
		G_h01_B3A6[0].mode |= O_STDIO;		/* shouldn't close if CLI */
		G_h01_B3A6[1].mode |= O_STDIO;
#endif
	}
	else {
		WaitPort(&pp->pr_MsgPort);
		G_h01_B3B0 = (struct WBStartup *)GetMsg(&pp->pr_MsgPort);
		if (G_h01_B3B0->sm_ArgList)
			CurrentDir(G_h01_B3B0->sm_ArgList->wa_Lock);
		wbparse(pp, G_h01_B3B0);
		G_h01_B3B4 = (char **)G_h01_B3B0;
	}
	G_h01_B3A6[0].fd = F_h00_86C0();
	if (G_h01_B3A6[1].fd = F_h00_86EE())
		G_h01_B3A6[2].fd = F_h00_86E0("*", MODE_OLDFILE);
	run_game_session(G_h01_B3B8, G_h01_B3B4);
	close_streams_and_exit(0);
}
