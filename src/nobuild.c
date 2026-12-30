#include <stdio.h>
#include <spawn.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h> 

int run_cmd(char **args, char **envp) {

  pid_t pid = 0;
  int status = 0;

  status = posix_spawnp(&pid, *args, NULL, NULL, args, envp);
  if (status != 0) {
    dprintf(STDERR_FILENO, "posix_spawn %d\n", status);
    return EXIT_FAILURE;
  }

  if (waitpid(pid, &status, 0) == -1) {
    perror("waitpid");
    return EXIT_FAILURE;
  }

  if (WIFEXITED(status)) {
    if (WEXITSTATUS(status) != 0)
      return WEXITSTATUS(status);

  } else if (WIFSIGNALED(status)) {
    printf("killed by signal %d\n", WTERMSIG(status));
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

int main(int argc, char **argv, char **envp) {

  printf("building STM32\n");

  char *srcs[] = {
    "src/main.c",
    "src/startup.c",
    NULL
  };

  char *objs[] = {
    "build/main.o",
    "build/startup.o",
    NULL
  };

  #define PRINT_ARR_STR(arr) do { for (int i = 0; (arr)[i]; i++) printf("%s\n", (arr)[i]); } while (0)

  #define ARM_CC "arm-none-eabi-gcc"
  #define STM32_FLAGS "-mcpu=cortex-m4", "-mthumb", "-ffreestanding", "-g"
  // v2 variadic
  #define CMD(name, ...) char *name[] = {__VA_ARGS__, NULL}
  // v3 superposed
  #define COMPILE_CMD(name, src, obj) CMD(name, ARM_CC, STM32_FLAGS, "-c", src, "-o", obj)

  // v1 classic
  // #define CMD(name, src, obj) char *name[] = {CC, STM32_FLAGS, "-c", src, "-o", obj, NULL}

  #define BUILD_DIR "build"
  struct stat st = {0};
  if (stat(BUILD_DIR, &st) == -1)
      mkdir(BUILD_DIR, 0700);

  for (int i = 0; srcs[i]; i++) {

    COMPILE_CMD(cmd, srcs[i], objs[i]);

    int status = 0;
    status = run_cmd(cmd, envp);
    if (status) {
      dprintf(STDERR_FILENO, "run_cmd: %d\n", status);
      exit(EXIT_FAILURE);
    }
  }

  #define LINKER "arm-none-eabi-ld"
  #define LINKER_SCRIPT "link/linker.ld"
  #define ELF "build/main.elf"
  #define LINKER_MIN_CMD_LEN 5

  int objs_n = sizeof(objs) / sizeof(objs[0]) - 1;
  char **cmd_link = malloc((objs_n + LINKER_MIN_CMD_LEN + 1) * sizeof(*cmd_link));
  if (!cmd_link) {
      dprintf(STDERR_FILENO, "malloc: failed\n");
      exit(EXIT_FAILURE);
  }

  int n = 0;

  cmd_link[n++] = LINKER;
  cmd_link[n++] = "-T";
  cmd_link[n++] = LINKER_SCRIPT;

  for (int i = 0; i < objs_n; i++)
    cmd_link[n++] = objs[i];

  cmd_link[n++] = "-o";
  cmd_link[n++] = ELF;
  cmd_link[n] = NULL;


  int status = 0;
  status = run_cmd(cmd_link, envp);
  free(cmd_link);
  if (status) {
    dprintf(STDERR_FILENO, "run_cmd: %d\n", status);
    exit(EXIT_FAILURE);
  }

  return EXIT_SUCCESS;
}
