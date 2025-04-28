/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** initialize_default_variables
*/

#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>

#include "env.h"

static void init_basic_vars(local_variable_t **vars)
{
    add_intern_var(vars, "_", NULL);
    add_intern_var(vars, "addsuffix", NULL);
    add_intern_var(vars, "anyerror", NULL);
    add_intern_var(vars, "argv", "");
    add_intern_var(vars, "autoexpand", NULL);
    add_intern_var(vars, "autolist", NULL);
    add_intern_var(vars, "cdtohome", NULL);
    add_intern_var(vars, "csubstnonl", NULL);
}

static void init_path_vars(local_variable_t **vars)
{
    char cwd[4096] = {0};

    if (!getcwd(cwd, sizeof(cwd)))
        strcpy(cwd, "/");
    add_intern_var(vars, "cwd", cwd);
    add_intern_var(vars, "dir", "/etc/csh/cshrc.d");
    add_intern_var(vars, "dirstack", cwd);
}

static void init_display_vars(local_variable_t **vars)
{
    add_intern_var(vars, "echo_style", "both");
    add_intern_var(vars, "edit", NULL);
}

static void init_user_vars(local_variable_t **vars)
{
    char uid_buf[20];
    char gid_buf[20];
    struct passwd *pw_uid = getpwuid(getuid());
    struct passwd *pw_gid = getpwuid(getgid());
    const char *user = pw_uid ? pw_uid->pw_name : "unknown";
    const char *group = pw_gid ? pw_gid->pw_name : "unknown";
    char *home = getenv("HOME");
    char *path = getenv("PATH");

    snprintf(uid_buf, sizeof(uid_buf), "%d", getuid());
    snprintf(gid_buf, sizeof(gid_buf), "%d", getgid());
    add_intern_var(vars, "euid", uid_buf);
    add_intern_var(vars, "euser", user);
    add_intern_var(vars, "gid", gid_buf);
    add_intern_var(vars, "group", group);
    add_intern_var(vars, "history", "100");
    add_intern_var(vars, "home", home ? home : "/");
    add_intern_var(vars, "killring", "30");
    add_intern_var(vars, "owd", NULL);
    add_intern_var(vars, "path", path ? path : "/bin:/usr/bin");
}

static void init_prompt_vars(local_variable_t **vars)
{
    add_intern_var(vars, "prompt", "%U%m%u:%B%~%b%# ");
    add_intern_var(vars, "prompt2", "%R? ");
    add_intern_var(vars, "prompt3", "CORRECT>%R (y|n|e|a)? ");
}

static void init_system_vars(local_variable_t **vars)
{
    char *shell = getenv("SHELL");
    char *shlvl = getenv("SHLVL");
    int lvl = shlvl ? atoi(shlvl) + 1 : 1;
    char shlvl_buf[20];
    char *term = getenv("TERM");
    char *tty_path = ttyname(STDIN_FILENO);
    struct passwd *pw_uid = getpwuid(getuid());
    const char *user = pw_uid ? pw_uid->pw_name : "unknown";

    add_intern_var(vars, "shell", shell ? shell : "/bin/tcsh");
    snprintf(shlvl_buf, sizeof(shlvl_buf), "%d", lvl);
    add_intern_var(vars, "shlvl", shlvl_buf);
    add_intern_var(vars, "status", "0");
    add_intern_var(vars, "tcsh", "6.24.10");
    add_intern_var(vars, "term", term ? term : "xterm-256color");
    add_intern_var(vars, "tty", tty_path ? tty_path : "unknown");
    add_intern_var(vars, "uid", getenv("UID") ? getenv("UID") : "1000");
    add_intern_var(vars, "user", user);
    add_intern_var(vars, "version", "tcsh 6.24.10 (Astron) 2023-04-14 (x86_6"
        "4-unknown-linux) options wide,nls,dl,al,kan,sm,rh,nd,color,filec");
}

local_variable_t *init_internal_variables(void)
{
    local_variable_t *vars = NULL;

    init_basic_vars(&vars);
    init_path_vars(&vars);
    init_display_vars(&vars);
    init_user_vars(&vars);
    init_prompt_vars(&vars);
    init_system_vars(&vars);
    return vars;
}
