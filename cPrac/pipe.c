#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int pipefd[2];
  int pipe2fd[2];

  char buf;
  int i = 0;
  char otherbuf;
  pid_t cpid;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <string>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  if (pipe(pipefd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }
  if (pipe(pipe2fd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }
  cpid = fork();
  if (cpid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  if (cpid == 0) {    /* Child reads from pipe 1 and writes to pipe 2*/
    close(pipefd[1]); /* Close unused write end */

    char data[1024];
    while (read(pipefd[0], &buf, 1) > 0) {
      // char upper = (char)toupper((unsigned char)buf);
      strcpy(&data[i], &buf);
      i++;
      write(STDOUT_FILENO, &buf, 1);
    }
    write(STDOUT_FILENO, "\n", 1);
    close(pipefd[0]);

    /* child closes unused read end from pipe 2 */
    close(pipe2fd[0]);
    write(pipe2fd[1], data, strlen(data));
    close(pipe2fd[1]);
    wait(NULL);
    _exit(EXIT_SUCCESS);

  } else {            /* Parent writes argv[1] to pipe1 and reads from pipe 2 */
    close(pipefd[0]); /* Close unused read end */
    write(pipefd[1], argv[1], strlen(argv[1]));
    close(pipefd[1]); /* Reader will see EOF */
    wait(NULL);       /* Wait for child */

    /* Parent closes unused write end */
    close(pipe2fd[1]);

    while (read(pipe2fd[0], &otherbuf, 1) > 0) {
      char uppercase = (char)toupper(otherbuf);
      write(STDOUT_FILENO, &uppercase, 1);
    }

    write(STDOUT_FILENO, "\n", 1);
    close(pipe2fd[0]);

    _exit(EXIT_SUCCESS);
  }
}
