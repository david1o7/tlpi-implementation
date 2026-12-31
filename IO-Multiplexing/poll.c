#include <stdlib.h>
#include <stdio.h>
#include <poll.h>
#include <string.h>
#include <unistd.h>

int main() {
	int pipefd[2];
	if (pipe(pipefd) == -1){
		perror("pipe");
		return 1;
	}

	pid_t pid = fork();
	if (pid == -1){
		perror("fork");
		return 1;
	}
	
	if (pid == 0){
		close(pipefd[0]);
		printf("[child] Sleeping for 2 secs before writing...\n");
		sleep(2);
		const char *msg = "Hello from child via pipe!";
		write(pipefd[1], msg, strlen(msg) + 1);
		close(pipefd[1]);
		return 0;
	} else {
		close(pipefd[1]);

		struct pollfd fds[1];
		fds[0].fd = pipefd[0];
		fds[0].events = POLLIN;

		printf("[parent] Waiting on poll() /timeout : 5s/ ...\n");
		int ready = poll(fds, 1, 5000);

		if (ready == -1){
			perror("poll");
			return 1;
		} else if (ready == 0) {
			printf("[Parent] Timed out! No date recieved.\n");
		} else {
			if (fds[0].revents & POLLIN){
				char buf[128];
				read(pipefd[0], buf, sizeof(buf));
				printf("[Parent] Data ready! Read: '%s'\n", buf);
			}
			
		}
		close(pipefd[0]);
	}
	return 0;
}
