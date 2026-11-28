

int main() {
  // Open file (Create R&W)
  int fd = open("tmp", ...)

      char *msg = "Hello I hope this works well!\n";
  int res = write(fd, msg, strlen(msg));

  while (true) {
    sleep(30);
  }
}
