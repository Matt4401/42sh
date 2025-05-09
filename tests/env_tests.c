/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test env
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "env.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(env, env_creation, .init = redirect_all_std)
{
    const environment_t *env = create_env();

    cr_assert_eq(env->nb_var, 0);
    cr_assert_not_null(env->variables);
    cr_assert_null(*env->variables);
}

Test(env, add_one_variable, .init = redirect_all_std)
{
    environment_t* env = create_env();
    env_var_t **variables;

    add_env_var(env, "variable", "value");
    variables = env->variables;
    cr_assert_str_eq((*variables)->var, "variable");
    cr_assert_str_eq((*variables)->value, "value");
    cr_assert_null((*variables)->next);
}

Test(env, add_variables, .init = redirect_all_std)
{
    environment_t *env = create_env();
    env_var_t *current;

    add_env_var(env, "variable", "value");
    add_env_var(env, "abc", "def");
    add_env_var(env, "123", "456");
    cr_assert_eq(env->nb_var, 3);
    current = *env->variables;
    cr_assert_str_eq(current->var, "variable");
    cr_assert_str_eq(current->value, "value");
    current = current->next;
    cr_assert_str_eq(current->var, "abc");
    cr_assert_str_eq(current->value, "def");
    current = current->next;
    cr_assert_str_eq(current->var, "123");
    cr_assert_str_eq(current->value, "456");
    cr_assert_null(current->next);
}

Test(env, remove_one_variable, .init = redirect_all_std)
{
    environment_t *env = create_env();

    add_env_var(env, "PATH", "/usr/bin");
    cr_assert_str_eq((*env->variables)->var, "PATH");
    cr_assert_str_eq((*env->variables)->value, "/usr/bin");
    cr_assert_null((*env->variables)->next);
    delete_env_var(env, "PATH");
    cr_assert_null(*env->variables);
}

Test(env, remove_multiple_variables, .init = redirect_all_std)
{
    environment_t *env = create_env();
    env_var_t *current;

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    delete_env_var(env, "var2");
    delete_env_var(env, "var1");
    delete_env_var(env, "var5");
    current = *env->variables;
    cr_assert_str_eq(current->var, "var3");
    cr_assert_str_eq(current->value, "val3");
    cr_assert_not_null(current->next);
    current = current->next;
    cr_assert_str_eq(current->var, "var4");
    cr_assert_str_eq(current->value, "val4");
    cr_assert_null(current->next);
}


Test(env, get_first_variable, .init = redirect_all_std)
{
    environment_t* env = create_env();
    env_var_t *result;

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    result = get_env_var(env, "var1");
    cr_assert_not_null(result);
    cr_assert_str_eq(result->var, "var1");
    cr_assert_str_eq(result->value, "val1");
}

Test(env, get_middle_variable, .init = redirect_all_std)
{
    environment_t* env = create_env();
    env_var_t *result;

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    result = get_env_var(env, "var3");
    cr_assert_not_null(result);
    cr_assert_str_eq(result->var, "var3");
    cr_assert_str_eq(result->value, "val3");
}

Test(env, get_last_variable, .init = redirect_all_std)
{
    environment_t* env = create_env();
    env_var_t *result;

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    result = get_env_var(env, "var5");
    cr_assert_not_null(result);
    cr_assert_str_eq(result->var, "var5");
    cr_assert_str_eq(result->value, "val5");
}

Test(env, array_to_linked_list, .init = redirect_all_std)
{
    environment_t *env;
    env_var_t *current;
    char *env_array[] = {
        "var1=val1",
        "var2=val2",
        "var3=val3",
        "var4=val4",
        "var5=val5",
        NULL
    };

    env = get_env_as_ll(env_array);
    current = *env->variables;
    cr_assert_not_null(current);
    cr_assert_str_eq(current->var, "var1");
    cr_assert_str_eq(current->value, "val1");
    cr_assert_not_null(current->next);
    current = current->next;
    cr_assert_str_eq(current->var, "var2");
    cr_assert_str_eq(current->value, "val2");
    cr_assert_not_null(current->next);
    current = current->next;
    cr_assert_str_eq(current->var, "var3");
    cr_assert_str_eq(current->value, "val3");
    cr_assert_not_null(current->next);
    current = current->next;
    cr_assert_str_eq(current->var, "var4");
    cr_assert_str_eq(current->value, "val4");
    cr_assert_not_null(current->next);
    current = current->next;
    cr_assert_str_eq(current->var, "var5");
    cr_assert_str_eq(current->value, "val5");
    cr_assert_null(current->next);
}

Test(env, linked_list_to_array, .init = redirect_all_std)
{
    environment_t *env = create_env();
    char **env_array;

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    env_array = get_env_as_array(env);
    cr_assert_not_null(env_array);
    cr_assert_str_eq(env_array[0], "var1=val1");
    cr_assert_str_eq(env_array[1], "var2=val2");
    cr_assert_str_eq(env_array[2], "var3=val3");
    cr_assert_str_eq(env_array[3], "var4=val4");
    cr_assert_str_eq(env_array[4], "var5=val5");
}

Test(env, free_empty_env, .init = redirect_all_std)
{
    environment_t *env = create_env();

    free_env(env);
}

Test(env, free_env_one_var, .init = redirect_all_std)
{
    environment_t *env = create_env();

    add_env_var(env, "var1", "val1");
    free_env(env);
}

Test(env, free_env_multiple_vars, .init = redirect_all_std)
{
    environment_t *env = create_env();

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    free_env(env);
}

Test(env, syntax_check_basic, .init = redirect_all_std)
{
    cr_assert(check_env_var_syntax("VARIABLE"));
}

Test(env, syntax_digit_at_beginning, .init = redirect_all_std)
{
    cr_assert_not(check_env_var_syntax("1TEST"));
}

Test(env, syntax_underscore_at_beginning, .init = redirect_all_std)
{
    cr_assert(check_env_var_syntax("_VAR"));
}

Test(env, syntax_period_in_the_middle, .init = redirect_all_std)
{
    cr_assert(check_env_var_syntax("VAR.IABLE"));
}

Test(env, syntax_period_in_the_beginning, .init = redirect_all_std)
{
    cr_assert_not(check_env_var_syntax(".VARIABLE"));
}

Test(env, syntax_invalid_character, .init = redirect_all_std)
{
    cr_assert_not(check_env_var_syntax("a.b@c.fr"));
}

// Error handling

Test(env, add_with_null_env, .init = redirect_all_std)
{
    add_env_var(NULL, "var", "val");
}

Test(env, add_with_null_var, .init = redirect_all_std)
{
    environment_t *env = create_env();

    add_env_var(env, NULL, "val");
    cr_assert_null(*env->variables);
}

Test(env, add_with_null_val, .init = redirect_all_std)
{
    environment_t *env = create_env();

    add_env_var(env, "var", NULL);
    cr_assert_null(*env->variables);
}

Test(env, delete_with_null_env, .init = redirect_all_std)
{
    delete_env_var(NULL, "var");
}

Test(env, delete_with_null_var, .init = redirect_all_std)
{
    environment_t *env = create_env();

    delete_env_var(env, NULL);
}

Test(env, delete_non_existent_var, .init = redirect_all_std)
{
    environment_t *env = create_env();
    env_var_t *current;

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    delete_env_var(env, "var3");
    current = *env->variables;
    cr_assert_str_eq(current->var, "var1");
    cr_assert_str_eq(current->value, "val1");
    cr_assert_not_null(current->next);
    current = current->next;
    cr_assert_str_eq(current->var, "var2");
    cr_assert_str_eq(current->value, "val2");
    cr_assert_null(current->next);
}

Test(env, get_with_null_env, .init = redirect_all_std)
{
    cr_assert_null(get_env_var(NULL, "var"));
}

Test(env, get_with_null_var, .init = redirect_all_std)
{
    const environment_t *env = create_env();

    cr_assert_null(get_env_var(env, NULL));
}

Test(env, get_with_non_existent_var, .init = redirect_all_std)
{
    environment_t* env = create_env();

    add_env_var(env, "var1", "val1");
    add_env_var(env, "var2", "val2");
    add_env_var(env, "var3", "val3");
    add_env_var(env, "var4", "val4");
    add_env_var(env, "var5", "val5");
    cr_assert_null(get_env_var(env, "var6"));
}

Test(env, linked_list_to_array_null_env, .init = redirect_all_std)
{
    cr_assert_null(get_env_as_array(NULL));
}

Test(env, free_with_null_env, .init = redirect_all_std)
{
    free_env(NULL);
}

Test(env_tests, get_basic_info_validates_basic_info, .init = redirect_all_std)
{
    char hostname[MAX_HOST_NAME + 1];
    char cwd[PATH_MAX];
    const char *user = NULL;
    const char *group = NULL;

    get_basic_info(hostname, cwd, &user, &group);
    cr_assert_not_null(hostname);
    cr_assert_not_null(cwd);
    cr_assert_not_null(user);
    cr_assert_not_null(group);
}

Test(env_tests, build_default_env_creates_default_env, .init = redirect_all_std)
{
    environment_t *env = create_env();

    build_default_env(env);
    cr_assert_not_null(env->variables);
    cr_assert_eq(env->nb_var, 12);
}

Test(env_tests, add_env_var_adds_variable_to_env, .init = redirect_all_std)
{
    environment_t *env = create_env();
    
    add_env_var(env, "TEST_VAR", "test_value");
    cr_assert_eq(env->nb_var, 1);
}

Test(path_conversion, local_to_env_path_format_valid, .init = redirect_all_std) {
    char *result = local_to_env_path_format("(/bin /usr/bin)");
    cr_assert_str_eq(result, "/bin:/usr/bin");
    free(result);
}

Test(path_conversion, local_to_env_path_format_invalid_format, .init = redirect_all_std) {
    char *result = local_to_env_path_format("/bin /usr/bin");
    cr_assert_null(result);
}

Test(path_conversion, local_to_env_path_format_empty_string, .init = redirect_all_std) {
    char *result = local_to_env_path_format("");
    cr_assert_null(result);
}

Test(path_conversion, env_to_local_path_format_single_path, .init = redirect_all_std) {
    char *result = env_to_local_path_format("/usr/local/bin");
    cr_assert_str_eq(result, "(/usr/local/bin)");
    free(result);
}

Test(path_conversion, convert_path_format_from_42sh, .init = redirect_all_std) {
    char *result = convert_path_format("(/opt/bin /bin)");
    cr_assert_str_eq(result, "/opt/bin:/bin");
    free(result);
}

Test(path_conversion, convert_path_format_from_env, .init = redirect_all_std) {
    char *result = convert_path_format("/opt/bin:/bin");
    cr_assert_str_eq(result, "(/opt/bin /bin)");
    free(result);
}

Test(path_conversion, convert_path_format_empty_input, .init = redirect_all_std) {
    char *result = convert_path_format("");
    cr_assert_null(result);
}

Test(path_conversion, convert_path_format_null_input, .init = redirect_all_std) {
    char *result = convert_path_format(NULL);
    cr_assert_null(result);
}
