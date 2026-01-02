#define NOB_IMPLEMENTATION
#include "nob.h"
#define BUILD_DIR "./build"

void cc(Nob_Cmd *cmd)
{
    nob_cmd_append(cmd, "g++");
    nob_cmd_append(cmd, "-Wall", "-Wextra", "-ggdb");
    nob_cmd_append(cmd, "-Wno-missing-field-initializers");
    nob_cmd_append(cmd, "-Wno-unused-parameter");
    nob_cmd_append(cmd, "-std=c++2b");
    nob_cmd_append(cmd, "-I./raylib/include");
}

void libs(Nob_Cmd *cmd)
{
    nob_cmd_append(cmd, "-Wl,-rpath=./raylib/lib/");
    nob_cmd_append(cmd, "-Wl,-rpath="BUILD_DIR);
    nob_cmd_append(cmd, "-L./raylib/lib");
    nob_cmd_append(cmd, "-l:libraylib.so");
}

bool build_main(Nob_Cmd* cmd)
{
    cmd->count = 0;
    cc(cmd);
    nob_cmd_append(cmd, "-o", BUILD_DIR"/main");
    nob_cmd_append(cmd, "main.cpp");
    libs(cmd);
    return nob_cmd_run_sync(*cmd);
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    if (!nob_mkdir_if_not_exists(BUILD_DIR)) return 1;
    Nob_Cmd cmd = {0};
    if(!build_main(&cmd)) return 1;
    return 0;
}
