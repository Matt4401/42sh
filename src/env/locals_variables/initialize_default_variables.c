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
#include "builtin_commands.h"

static void init_basic_vars(local_variable_t **vars, bool is_default_env)
{
    if (!is_default_env)
        add_intern_var(vars, "_", NULL);
    add_intern_var(vars, "addsuffix", NULL);
    add_intern_var(vars, "anyerror", NULL);
    add_intern_var(vars, "argv", "()");
    if (!is_default_env) {
        add_intern_var(vars, "autoexpand", NULL);
        add_intern_var(vars, "autolist", NULL);
    }
    add_intern_var(vars, "cdtohome", NULL);
    add_intern_var(vars, "csubstnonl", NULL);
}

static void init_path_vars(local_variable_t **vars, bool is_default_env)
{
    char cwd[MAX_PATH_LENGTH] = {0};

    if (!getcwd(cwd, sizeof(cwd)))
        strcpy(cwd, "/");
    add_intern_var(vars, "cwd", cwd);
    if (!is_default_env)
        add_intern_var(vars, "dir", "/etc/csh/cshrc.d");
    add_intern_var(vars, "dirstack", cwd);
}

static void init_display_vars(local_variable_t **vars)
{
    add_intern_var(vars, "echo_style", "both");
    add_intern_var(vars, "edit", NULL);
}

static void fetch_user_info(user_info_t *info)
{
    struct passwd *pw_uid = getpwuid(getuid());
    struct passwd *pw_gid = getpwuid(getgid());
    char *converted = NULL;

    info->user = pw_uid ? pw_uid->pw_name : "unknown";
    info->group = pw_gid ? pw_gid->pw_name : "unknown";
    info->home = getenv("HOME");
    converted = convert_path_format(getenv("PATH"));
    info->path = converted;
    snprintf(info->uid_buf, sizeof(info->uid_buf), "%d", getuid());
    snprintf(info->gid_buf, sizeof(info->gid_buf), "%d", getgid());
}

static void init_user_vars(local_variable_t **vars, bool is_default_env)
{
    user_info_t info;

    fetch_user_info(&info);
    add_intern_var(vars, "euid", info.uid_buf);
    add_intern_var(vars, "euser", info.user);
    add_intern_var(vars, "gid", info.gid_buf);
    add_intern_var(vars, "group", info.group);
    add_intern_var(vars, "history", "100");
    if (info.home && !is_default_env)
        add_intern_var(vars, "home", info.home);
    add_intern_var(vars, "killring", "30");
    add_intern_var(vars, "owd", NULL);
    add_intern_var(vars, "path", info.path ? info.path : "(/usr/bin /bin)");
    free(info.path);
}

static void init_prompt_vars(local_variable_t **vars, bool is_default_env)
{
    if (!is_default_env)
        add_intern_var(vars, "prompt", "%U%m%u:%B%~%b%# ");
    else
        add_intern_var(vars, "prompt", "%# ");
    add_intern_var(vars, "prompt2", "%R? ");
    add_intern_var(vars, "prompt3", "CORRECT>%R (y|n|e|a)? ");
}

static int get_positive_int_length(int num)
{
    int length = 0;

    while (num > 0) {
        num /= 10;
        length++;
    }
    return length + 1;
}

static void init_shell_vars(local_variable_t **vars)
{
    char *shell = getenv("SHELL");
    char *shlvl = getenv("SHLVL");
    int lvl = shlvl ? atoi(shlvl) + 1 : 1;
    char *shlvl_buf = malloc(sizeof(char) * get_positive_int_length(lvl));

    add_intern_var(vars, "shell", shell ? shell : "/bin/tcsh");
    if (shlvl_buf) {
        snprintf(shlvl_buf, get_positive_int_length(lvl), "%d", lvl);
        add_intern_var(vars, "shlvl", shlvl_buf);
        free(shlvl_buf);
    }
    add_intern_var(vars, "status", "0");
    add_intern_var(vars, "tcsh", "6.24.10");
}

static void init_system_vars(local_variable_t **vars, bool is_default_env,
    struct passwd *pw_uid)
{
    char *term = getenv("TERM");
    char *tty_path = ttyname(STDIN_FILENO);
    const char *user = pw_uid ? pw_uid->pw_name : "unknown";

    if (term && !is_default_env)
        add_intern_var(vars, "term", term);
    add_intern_var(vars, "tty", tty_path ? tty_path : "unknown");
    add_intern_var(vars, "uid", getenv("UID") ? getenv("UID") : "1000");
    add_intern_var(vars, "user", user);
    add_intern_var(vars, "version", "tcsh 6.24.10 (Astron) 2023-04-14 (x86_6"
        "4-unknown-linux) options wide,nls,dl,al,kan,sm,rh,nd,color,filec");
}

local_variable_t *init_internal_variables(bool is_default_env)
{
    local_variable_t *vars = NULL;
    struct passwd *pw_uid = getpwuid(getuid());

    init_basic_vars(&vars, is_default_env);
    init_path_vars(&vars, is_default_env);
    init_display_vars(&vars);
    init_user_vars(&vars, is_default_env);
    init_prompt_vars(&vars, is_default_env);
    init_shell_vars(&vars);
    init_system_vars(&vars, is_default_env, pw_uid);
    return vars;
}
