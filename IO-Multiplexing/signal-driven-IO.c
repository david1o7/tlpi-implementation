#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>

static volatile sig_atomic_t gotSigio = 0; //atomically read and written so it doesnt get corrupted on being interrupted during a unexpected signal

static void sigioHandler(int sig) {
	(void) sig;
	gotSigio = 1; //proper signal handler
}

int main() {
	struct sigaction sa;
	sigemptyset(&sa.sa_mask); //clearing the newly allocated space for the sig action instance i am implementing
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigioHandler;

	if (sigaction(SIGIO, &sa, NULL) == -1){
		perror("sigaction");
		return 1;
	}

	if (fcntl(STDIN_FILENO, F_SETOWN, getpid()) == -1){
		perror("fcntl(F_SETOWN)");
		return 1;
	}

	int flags = fcntl(STDIN_FILENO, F_GETFL);
	if (fcntl(STDIN_FILENO, F_SETFL, flags | O_ASYNC | O_NONBLOCK) == -1){
		perror("fcntl(F_SETFL)");
		return 1;
	}

	printf("Type something and press Enter (type 'q' to quit): \n");

	int count = 0;
	char ch;
	while (1) {
		//simulate doing other work in the mean while
		usleep(200000);//200ms
		count++;

		if (gotSigio) {
			gotSigio = 0;

			while (read(STDIN_FILENO, &ch, 1) > 0) {
				if (ch == 'q') {
					printf("\nQuitting after %d loop ticks.\n", count);
						return 1;
				}
				if (ch != '\n') {
					printf("[SIGIO Caught! Tick %d] read char: %c\n", count,  ch);
				}
			}
		}
	}
	return 0;
}
