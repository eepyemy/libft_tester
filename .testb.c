#include ".for_each_tests.h"
#include "../libft.h"
#include <stdio.h>
#include <ctype.h>
#include <bsd/string.h>
#include <stdlib.h>


//from mini moulinette terminal color codes
#define GREEN "\033[38;5;84m"
#define LORANGE "\033[38;5;216m"
#define LGREEN "\033[38;5;115m"
#define LPINK "\033[38;5;225m"
#define YELLOW "\033[38;5;220m"
#define RED "\033[38;5;196m"
#define BLUE "\033[38;5;45m"
#define PURPLE "\033[38;5;63m"
#define PINK "\033[38;5;207m"
#define BLACK "\033[38;5;0m"
#define BG_GREEN "\033[48;5;82m"
#define BG_RED "\033[48;5;197m"
#define BG_YELLOW "\033[48;5;220m"
#define BG_PINK "\033[48;5;207m"
#define GREY "\033[38;5;8m"
#define BOLD "\033[1m"
#define DEFAULT "\033[0m"
#define CHECKMARK "\xE2\x9C\x93"
#define BG_DARK_RED "\033[48;5;88m"
#define WHITE "\033[38;5;15m"

// test macros
#define print(x) if (!SHORT) printf(YELLOW "\n%s: %s" DEFAULT, #x, x)
#define TO_STR(x) #x
#define CMP_FLAT(x, y) (((x != 0) && (y != 0)) || ((x == 0) && (y == 0)) )? 1 : 0
#define CMP_FLAT_SIGNED(x, y) (((x > 0) && (y > 0)) || ((x == 0) && (y == 0)) || ((x < 0) && (y < 0)) ) ? 1 : 0
#define assert(x) assert_with_message(x, #x)
#define assert_expressions(exp1, exp2, cmpf) cmp_with_msg(exp1, exp2, TO_STR(exp1), TO_STR(_##exp2), cmpf)
#define assert_expressions_int(exp1, exp2, cmpf) cmp_with_msg_int(exp1, exp2, TO_STR(exp1), TO_STR(_##exp2), cmpf)
#define announce(x, ident) if (!SHORT) printf(YELLOW "\n" ident "%s" DEFAULT, #x); x
#define header_message(x) printf(PINK "\n\n[%s]" DEFAULT, x)

#define TESTS(print_func, func1, func2, poly_cmp, ...) \
header_message(TO_STR(func1)); \
FOR_EACH(print_func, func1, func2, poly_cmp, __VA_ARGS__);

#define TESTS_MULTI(print_func, func1, func2, poly_cmp, ...) \
header_message(TO_STR(func1)); \
FOR_EACH_MULTI(print_func, func1, func2, poly_cmp, __VA_ARGS__);

#define TESTS_CMP(result_assert, func1, func2, result_cmp, ...) \
header_message(TO_STR(func1)); \
FOR_EACH_ASSERT(result_assert, func1, func2, result_cmp, __VA_ARGS__);

#define TESTS_CMP_MULTI(result_assert, func1, func2, result_cmp, ...) \
header_message(TO_STR(func1)); \
FOR_EACH_ASSERT_MULTI(result_assert, func1, func2, result_cmp, __VA_ARGS__);

#define TESTS_MEM(result_assert, func1, func2, result_cmp, memassert, narg_pointer, ...) \
header_message(TO_STR(func1)); \
FOR_EACH_ASSERT_MEM_MULTI(result_assert, func1, func2, result_cmp, memassert, narg_pointer, __VA_ARGS__);
// multi, test -> ctype
// is -> assert ctypeismore

#include ".config.h"
#include <unistd.h>

int	cmp_flat(size_t arg1, size_t arg2) { return CMP_FLAT(arg1, arg2); }
int cmp_flat_signed(int arg1, int arg2) { return CMP_FLAT_SIGNED(arg1, arg2); }
int cmp(size_t x, size_t y) { return x == y; }

int	assert_with_message(int expression, const char *message)
{
	fflush(stdout);
	usleep(SLEEP_TIME);
	if (!SHORT)
		printf("\n");
	if (expression)
		printf(GREEN " [OK]");
	else
		printf(RED BG_YELLOW " [KO]" BG_DARK_RED);
	if (!SHORT)
		printf(YELLOW "  %s" DEFAULT, message);
	else
		printf(DEFAULT);
	return (expression);
}

int	cmp_with_msg(size_t	exp1, size_t exp2,  
	const char *exp1_msg,  
	const char *exp2_msg, int (*cmp)(size_t , size_t))
{
	fflush(stdout);
	usleep(SLEEP_TIME);
	int _r = cmp(exp1, exp2);
	if (!SHORT)
		printf("\n");
	if (_r)
		printf(GREEN " [OK]");
	else
		printf(RED BG_YELLOW " [KO]" BG_DARK_RED);
	if (!SHORT)
		printf(YELLOW "  %s == %s" DEFAULT, exp1_msg, exp2_msg);
	else
		printf(DEFAULT);
	if (!_r && !SHORT)
		printf("\n" YELLOW BG_DARK_RED "        ╰%s = %d" DEFAULT 
			"\n" YELLOW BG_DARK_RED "        ╰%s = %d" DEFAULT, 
			exp1_msg, (int) exp1, 
			exp2_msg, (int) exp2);
	if (VERBOSE && !SHORT && _r)
		printf("\n" GREEN "        ╰%s = %d" DEFAULT 
			"\n" GREEN "        ╰%s = %d" DEFAULT, 
			exp1_msg, (int) exp1, 
			exp2_msg, (int) exp2);
	return (_r);
}

int	cmp_with_msg_int(int exp1, int exp2,  
	const char *exp1_msg,  
	const char *exp2_msg, int (*cmp)(int , int))
{
	fflush(stdout);
	usleep(SLEEP_TIME);
	int _r = cmp(exp1, exp2);
	if (!SHORT)
		printf("\n");
	if (_r)
		printf(GREEN " [OK]");
	else
		printf(RED BG_YELLOW " [KO]" BG_DARK_RED);
	if (!SHORT)
		printf(YELLOW "  %s == %s" DEFAULT, exp1_msg, exp2_msg);
	else
		printf(DEFAULT);
	if (!_r && !SHORT)
		printf("\n" YELLOW BG_DARK_RED "        ╰%s = %d" DEFAULT 
			"\n" YELLOW BG_DARK_RED "        ╰%s = %d" DEFAULT, 
			exp1_msg, (int) exp1, 
			exp2_msg, (int) exp2);
	if (VERBOSE && !SHORT && _r)
		printf("\n" GREEN "        ╰%s = %d" DEFAULT 
			"\n" GREEN "        ╰%s = %d" DEFAULT, 
			exp1_msg, (int) exp1, 
			exp2_msg, (int) exp2);
	return (_r);
}


void	memprint_indent(void *start, const char* indent, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (i % 16 == 0)
			printf(DEFAULT "\n" "%s", indent);
		printf(MEM_VIEW_MODE, *((char *)(start+i)));
		i++;
	}
	printf(DEFAULT);
}

int	cmp_mems_with_msg(const char* indentation, void *m1, void *m2, size_t m1size, size_t m2size, char *exp1_msg,  
	char *exp2_msg)
{
	fflush(stdout);
	usleep(SLEEP_TIME);
	char *indent =  WHITE BG_DARK_RED "		";
	char *info_indent = WHITE "		";
	int _r = 0;
	int max_size;
	char*	new_indent;
	char*	new_info_indent;

	new_indent = ft_strjoin(indentation, indent);
	new_info_indent = ft_strjoin(indentation, info_indent);
		
	if (m1size > m2size)
		max_size = m1size;
	else
		max_size = m2size;
	if (m1 != NULL && m2 != NULL)
		_r = memcmp(m1, m2, max_size) == 0;
	else
		_r = (m1 == m2);
	if (!SHORT)
		printf("\n");
	if (_r)
		printf(GREEN " [OK]");
	else
		printf(RED BG_YELLOW " [KO]" BG_DARK_RED);
	if (!SHORT)
		printf(YELLOW "%s  [MEM]%s == %s" DEFAULT, indentation, exp1_msg, exp2_msg);
	else
		printf(DEFAULT);
	if (!_r && !SHORT)
	{
		if (m1 != NULL){
			printf("\n%s" YELLOW BG_DARK_RED "        ╰%s :" DEFAULT, indentation, exp1_msg);
			memprint_indent(m1, new_indent, m1size);
		}
		else
			PRINT(m1, "1st", 0);
		if (m2 != NULL){
			printf("\n%s" YELLOW BG_DARK_RED "        ╰%s :" DEFAULT, indentation, exp2_msg);
			memprint_indent(m2, new_indent, m2size);
		}
		else
			PRINT(m2, "2nd", 0);
		
	}
	if (_r && VERBOSE && !SHORT)
	{
		if (m1 != NULL){
			printf("\n%s" GREEN "        ╰%s :" DEFAULT, indentation, exp1_msg);
			memprint_indent(m1, new_info_indent, m1size);
		}
		else
			PRINT(m1, "1st", 1);
		if (m2 != NULL){
			printf("\n%s" GREEN "        ╰%s :" DEFAULT, indentation, exp2_msg);
			memprint_indent(m2, new_info_indent, m2size);
		}
		else
			PRINT(m2, "2nd", 1);
	}
	free(new_indent);
	free(new_info_indent);
	return (_r);
}

int	cmp_mem_with_msg(const char* indentation, void *m1, void *m2, size_t nbytes, const char *exp1_msg,  
	const char *exp2_msg)
{
	fflush(stdout);
	usleep(SLEEP_TIME);
	char *indent =  WHITE BG_DARK_RED "		";
	char *info_indent = WHITE "		";
	int _r = 0;
	char*	new_indent;
	char*	new_info_indent;

	new_indent = ft_strjoin(indentation, indent);
	new_info_indent = ft_strjoin(indentation, info_indent);
	
	if (m1 != NULL && m2 != NULL)
		_r = memcmp(m1, m2, nbytes) == 0;
	else
		_r = (m1 == m2);
	if (!SHORT)
		printf("\n");
	if (_r)
		printf(GREEN " [OK]");
	else
		printf(RED BG_YELLOW " [KO]" BG_DARK_RED);
	if (!SHORT)
		printf(YELLOW "  [MEM]%s == %s" DEFAULT, exp1_msg, exp2_msg);
	else
		printf(DEFAULT);
	if (!_r && !SHORT)
	{
		if (m1 != NULL){
			printf("\n%s" YELLOW BG_DARK_RED "        ╰%s :" DEFAULT, indentation, exp1_msg);
			memprint_indent(m1, new_indent, nbytes);
		}
		else
			PRINT(m1, "1st", 0);
		if (m2 != NULL){
			printf("\n%s" YELLOW BG_DARK_RED "        ╰%s :" DEFAULT, indentation, exp2_msg);
			memprint_indent(m2, new_indent, nbytes);
		}
		else
			PRINT(m2, "2nd", 0);
	}
	if (_r && VERBOSE && !SHORT)
	{
		if (m1 != NULL){
			printf("\n%s" GREEN "        ╰%s :" DEFAULT, indentation, exp1_msg);
			memprint_indent(m1, new_info_indent, nbytes);
		}
		else
			PRINT(m1, "1st", 1);
		if (m2 != NULL){
			printf("\n%s" GREEN "        ╰%s :" DEFAULT, indentation, exp2_msg);
			memprint_indent(m2, new_info_indent, nbytes);
		}
		else
			PRINT(m2, "2nd", 1);
	}
	free(new_indent);
	free(new_info_indent);
	return (_r);
}

int	cmp_mem_reverse_with_msg(const char* indentation, void *m1, void *m2, size_t nbytes, const char *exp1_msg,  
	const char *exp2_msg)
{
	fflush(stdout);
	usleep(SLEEP_TIME);
	char *indent =  WHITE BG_DARK_RED "		";
	char *info_indent = WHITE "		";
	int _r = 0;
	char*	new_indent;
	char*	new_info_indent;

	new_indent = ft_strjoin(indentation, indent);
	new_info_indent = ft_strjoin(indentation, info_indent);
	
	if (m1 != NULL && m2 != NULL)
		_r = memcmp(m1, m2, nbytes) != 0;
	else
		_r = (m1 != m2);
	if (!SHORT)
		printf("\n");
	if (_r)
		printf(GREEN " [OK]");
	else
		printf(RED BG_YELLOW " [KO]" BG_DARK_RED);
	if (!SHORT)
		printf(YELLOW "  [MEM]%s != %s" DEFAULT, exp1_msg, exp2_msg);
	else
		printf(DEFAULT);
	if (!_r && !SHORT)
	{
		if (m1 != NULL){
			printf("\n%s" YELLOW BG_DARK_RED "        ╰%s :" DEFAULT, indentation, exp1_msg);
			memprint_indent(m1, new_indent, nbytes);
		}
		else
			PRINT(m1, "1st", 0);
		if (m2 != NULL){
			printf("\n%s" YELLOW BG_DARK_RED "        ╰%s :" DEFAULT, indentation, exp2_msg);
			memprint_indent(m2, new_indent, nbytes);
		}
		else
			PRINT(m2, "2nd", 0);
	}
	if (_r && VERBOSE && !SHORT)
	{
		if (m1 != NULL){
			printf("\n%s" GREEN "        ╰%s :" DEFAULT, indentation, exp1_msg);
			memprint_indent(m1, new_info_indent, nbytes);
		}
		else
			PRINT(m1, "1st", 1);
		if (m2 != NULL){
			printf("\n%s" GREEN "        ╰%s :" DEFAULT, indentation, exp2_msg);
			memprint_indent(m2, new_info_indent, nbytes);
		}
		else
			PRINT(m2, "2nd", 1);
	}
	free(new_indent);
	free(new_info_indent);
	return (_r);
}

#define test_mem_return(exp1, exp2, args, memsize) cmp_mem_with_msg("", exp1 args, exp2 args, memsize, #exp1 #args, #exp2 #args)
#define test_mem_against_result(exp1, exp2, memsize) cmp_mem_with_msg("", exp1, exp2, memsize, #exp1, #exp2)
#define test_mem_reverse_against_result(exp1, exp2, memsize) cmp_mem_reverse_with_msg("", exp1, exp2, memsize, #exp1, #exp2)
#define cmp_exp_lst(exp1, exp2, size1, size2) cmp_mems_with_msg("", exp1, exp2, size1, size2, #exp1, #exp2)
int	lst_cmp(t_list *l1, t_list *l2, size_t (*get_size)(void *), const char *message)
{
	int	i;

	if (l1 == NULL && l2 == NULL)
		return (assert(l1 == l2));
	i = 0;
	assert_with_message(l1 == l2, message);
	while(l1 != NULL && l2 != NULL)
	{
		cmp_exp_lst(l1->content, l2->content, get_size(l1->content)+1, get_size(l2->content)+1);
		l1 = l1->next;
		l2 = l2->next;
	}
	return (0);
}

void	dummy_del(void	*content)
{
	content = content + (6 * 0);
}

#define p(x) if (!SHORT) printf(YELLOW "\n" "%s" DEFAULT, #x); x
#define sep() if (!SHORT) printf("\n--------------------------------------------")
void	test_ft_lstnew()
{
	t_list *l1;
	t_list *l2;
	t_list *l3;

	header_message("ft_lstnew");
	sep();
	p(l1 = ft_lstnew("hello"));
	p(l1->next = ft_lstnew("no way"));
	test_mem_against_result(l1->content, "hello", 6);
	test_mem_against_result(l1->next->content, "no way", 7);
	test_mem_against_result(l1->next->next, NULL, 6);
	sep();
	p(l2 = ft_lstnew(""));
	test_mem_against_result(l2->content, "", 1);
	sep();
	p(l3 = ft_lstnew(NULL));
	test_mem_against_result(l3->content, NULL, 1);
	ft_lstclear(&l1, dummy_del);
	ft_lstclear(&l2, dummy_del);
	ft_lstclear(&l3, dummy_del);
}

void	test_ft_lstadd_front()
{
	header_message("ft_lstadd_front");
	t_list *l1;
	t_list *l2;
	t_list *l3;
	t_list *l4;

	sep();
	p(l1 = ft_lstnew("hello"));
	p(ft_lstadd_front(&l1, ft_lstnew("no way")));
	test_mem_against_result(l1->content, "no way", 7);
	test_mem_against_result(l1->next->content, "hello", 6);
	test_mem_against_result(l1->next->next, NULL, 6);
	sep();
	p(l2 = ft_lstnew(""));
	p(ft_lstadd_front(&l2, ft_lstnew("42")));
	p(ft_lstadd_front(&l2, ft_lstnew("43")));
	test_mem_against_result(l2->content, "43", 3);
	test_mem_against_result(l2->next->content, "42", 3);
	test_mem_against_result(l2->next->next->content, "", 1);
	sep();
	p(l3 = ft_lstnew(NULL));
	test_mem_against_result(l3->content, NULL, 1);
	p(ft_lstadd_front(&l3, ft_lstnew("42")));
	test_mem_against_result(l3->content, "42", 3);
	test_mem_against_result(l3->next->content, NULL, 1);

	sep();
	p(l4 = NULL);
	p(ft_lstadd_front(&l4, ft_lstnew("test")));
	test_mem_against_result(l4->content, "test", 5);
	test_mem_against_result(l4->next, NULL, 5);
	
	ft_lstclear(&l1, dummy_del);
	ft_lstclear(&l2, dummy_del);
	ft_lstclear(&l3, dummy_del);
	ft_lstclear(&l4, dummy_del);
}

void	test_ft_lstsize(void)
{
	header_message("ft_lstsize");
	t_list *l1;
	t_list *l2;
	t_list *l3;
	t_list *l4;

	sep();
	p(l1 = ft_lstnew("hello"));
	p(ft_lstadd_front(&l1, ft_lstnew("no way")));
	POLY_TEST_EXP(ft_lstsize(l1), 2, EQ);
	sep();
	p(l2 = ft_lstnew(""));
	p(ft_lstadd_front(&l2, ft_lstnew("42")));
	p(ft_lstadd_front(&l2, ft_lstnew("43")));
	POLY_TEST_EXP(ft_lstsize(l2), 3, EQ);
	sep();
	p(l3 = ft_lstnew(NULL));
	POLY_TEST_EXP(ft_lstsize(l3), 1, EQ);
	p(ft_lstadd_front(&l3, ft_lstnew("42")));
	POLY_TEST_EXP(ft_lstsize(l3), 2, EQ);
	sep();
	p(l4 = NULL);
	p(ft_lstadd_front(&l4, ft_lstnew("test")));
	POLY_TEST_EXP(ft_lstsize(l4), 1, EQ);
	sep();
	POLY_TEST_EXP(ft_lstsize(NULL), 0, EQ);

	ft_lstclear(&l1, dummy_del);
	ft_lstclear(&l2, dummy_del);
	ft_lstclear(&l3, dummy_del);
	ft_lstclear(&l4, dummy_del);
}

void	test_ft_lstlast(void)
{
	header_message("ft_lstlast");
	t_list *l1;
	t_list *l2;
	t_list *l3;
	t_list *l4;

	sep();
	p(l1 = ft_lstnew("hello"));
	p(ft_lstadd_front(&l1, ft_lstnew("no way")));
	test_mem_against_result(ft_lstlast(l1)->content, "hello", 6);
	sep();
	p(l2 = ft_lstnew(""));
	p(ft_lstadd_front(&l2, ft_lstnew("42")));
	p(ft_lstadd_front(&l2, ft_lstnew("43")));
	test_mem_against_result(ft_lstlast(l2)->content, "", 1);
	sep();
	p(l3 = ft_lstnew(NULL));
	test_mem_against_result(ft_lstlast(l3)->content, NULL, 6);
	p(ft_lstadd_front(&l3, ft_lstnew("42")));
	test_mem_against_result(ft_lstlast(l3)->content, NULL, 6);

	sep();
	p(l4 = NULL);
	p(ft_lstadd_front(&l4, ft_lstnew("test")));
	test_mem_against_result(ft_lstlast(l4)->content, "test", 5);
	
	ft_lstclear(&l1, dummy_del);
	ft_lstclear(&l2, dummy_del);
	ft_lstclear(&l3, dummy_del);
	ft_lstclear(&l4, dummy_del);
}

void	test_ft_lstadd_back(void)
{
	header_message("ft_lstadd_back");
	t_list *l1;
	t_list *l2;
	t_list *l3;
	t_list *l4;

	sep();
	p(l1 = ft_lstnew("hello"));
	p(ft_lstadd_back(&l1, ft_lstnew("no way")));
	test_mem_against_result(l1->content, "hello", 6);
	test_mem_against_result(l1->next->content, "no way", 7);
	test_mem_against_result(l1->next->next, NULL, 6);
	sep();
	p(l2 = ft_lstnew(""));
	p(ft_lstadd_back(&l2, ft_lstnew("42")));
	p(ft_lstadd_back(&l2, ft_lstnew("43")));
	test_mem_against_result(l2->content, "", 1);
	test_mem_against_result(l2->next->content, "42", 3);
	test_mem_against_result(l2->next->next->content, "43", 3);
	sep();
	p(l3 = ft_lstnew(NULL));
	test_mem_against_result(l3->content, NULL, 1);
	p(ft_lstadd_back(&l3, ft_lstnew("42")));
	test_mem_against_result(l3->content, NULL, 1);
	test_mem_against_result(l3->next->content, "42", 3);

	sep();
	p(l4 = NULL);
	p(ft_lstadd_back(&l4, ft_lstnew("test")));
	test_mem_against_result(l4->content, "test", 5);
	test_mem_against_result(l4->next, NULL, 5);
	
	ft_lstclear(&l1, dummy_del);
	ft_lstclear(&l2, dummy_del);
	ft_lstclear(&l3, dummy_del);
	ft_lstclear(&l4, dummy_del);
}

void	test_ft_lstdelone(void)
{
	header_message("ft_lstdelone");
	t_list *l1;
	char	*t;

	sep();
	p(l1 = ft_lstnew(ft_strdup("hello")));
	p(t = ft_strdup("calloc"));
	p(ft_lstadd_back(&l1, ft_lstnew(t)));
	test_mem_against_result(l1->next->content, "calloc", 7);
	p(ft_lstdelone(l1->next, free));
	test_mem_reverse_against_result(t, "calloc", 7);
	ft_lstdelone(l1, free);

	//ft_lstclear(&l1, dummy_del);
	//free(t);
}

void	test_ft_lstclear(void)
{
	header_message("ft_lstclear");
	t_list *l1;

	sep();
	p(l1 = ft_lstnew(ft_strdup("hello")));
	test_mem_against_result(l1->content, "hello", 6);
	p(ft_lstadd_back(&l1, ft_lstnew(ft_strdup("it's me"))));
	test_mem_against_result(ft_lstlast(l1)->content, "it's me", 8);
	p(ft_lstadd_back(&l1, ft_lstnew(ft_strdup("mario"))));
	test_mem_against_result(ft_lstlast(l1)->content, "mario", 6);
	p(ft_lstclear(&l1, &free));
	test_mem_against_result(l1, NULL, 1);
}

void	printc(void*	content)
{
	if (!SHORT) printf("\n%s", (char*) content);
}

void	test_ft_lstiter(void)
{
	header_message("ft_lstiter");
	t_list *l1;

	sep();
	p(l1 = ft_lstnew(ft_strdup("hello")));
	test_mem_against_result(l1->content, "hello", 6);
	p(ft_lstadd_back(&l1, ft_lstnew(ft_strdup("it's me"))));
	test_mem_against_result(ft_lstlast(l1)->content, "it's me", 8);
	p(ft_lstadd_back(&l1, ft_lstnew(ft_strdup("mario"))));
	test_mem_against_result(ft_lstlast(l1)->content, "mario", 6);
	p(ft_lstiter(l1, &printc));
	ft_lstclear(&l1, &free);
}

void	*change(void*	content)
{
	char*	r;

	r = ft_strdup((char *) content);
	r[0] = '1';
	return (r);
}

void	test_ft_lstmap(void)
{
	header_message("ft_lstmap");
	t_list *l1;
	t_list *l2;

	sep();
	p(l1 = ft_lstnew(ft_strdup("hello")));
	test_mem_against_result(l1->content, "hello", 6);
	p(ft_lstadd_back(&l1, ft_lstnew(ft_strdup("it's me"))));
	test_mem_against_result(ft_lstlast(l1)->content, "it's me", 8);
	p(ft_lstadd_back(&l1, ft_lstnew(ft_strdup("mario"))));
	test_mem_against_result(ft_lstlast(l1)->content, "mario", 6);
	p(l2 = ft_lstmap(l1, &change, &printc));
	test_mem_against_result(l2->content, "1ello", 6);
	test_mem_against_result(l2->next->content, "1t's me", 8);
	test_mem_against_result(ft_lstlast(l2)->content, "1ario", 6);
	ft_lstclear(&l1, &free);
	ft_lstclear(&l2, &free);
}

void	test_all(void)
{
test_ft_lstnew();
test_ft_lstadd_front();
test_ft_lstsize();
test_ft_lstlast();
test_ft_lstadd_back();
test_ft_lstdelone();
test_ft_lstclear();
test_ft_lstiter();
test_ft_lstmap();
}


void	test_func(const char* func_name)
{
if(!strcmp(func_name, "ft_lstnew")) test_ft_lstnew();
if(!strcmp(func_name, "ft_lstadd_front")) test_ft_lstadd_front();
if(!strcmp(func_name, "ft_lstsize")) test_ft_lstsize();
if(!strcmp(func_name, "ft_lstlast")) test_ft_lstlast();
if(!strcmp(func_name, "ft_lstadd_back")) test_ft_lstadd_back();
if(!strcmp(func_name, "ft_lstdelone")) test_ft_lstdelone();
if(!strcmp(func_name, "ft_lstclear")) test_ft_lstclear();
if(!strcmp(func_name, "ft_lstiter")) test_ft_lstiter();
if(!strcmp(func_name, "ft_lstmap")) test_ft_lstmap();

}

int	main(int argc, char *argv[])
{
	int		i;

	i = 1;
	while(i <= argc - 1)
	{
		test_func(argv[i]);
		i++;
	}
	if(argc == 1)
		test_all();
	printf("\n");
	return (0);
}
