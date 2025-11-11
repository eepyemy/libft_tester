/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   .test.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eepyemy <emy.ict@proton.me>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 15:29:39 by eepyemy           #+#    #+#             */
/*   Updated: 2025/11/11 13:23:14 by eepyemy          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"
#include <stdio.h>
#include <ctype.h>
#include <bsd/string.h>
#include <stdlib.h>
#include ".for_each_tests.h"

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

int	cmp_mem_free_both_with_msg(const char* indentation, void *m1, void *m2, size_t nbytes, const char *exp1_msg,  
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
	free(m1);
	free(m2);
	return (_r);
}

int	cmp_mem_free_with_msg(const char* indentation, void *m1, void *m2, size_t nbytes, const char *exp1_msg,  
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
	free(m1);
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

int	false_func(int x) { return (x++,0); }


void	test_ft_isalpha(void)
{
	TESTS(assert, ft_isalpha, isalpha, EQ_FLAT, 
		'b', '\123', 'A', 'Z', 'z', '\n', '\t', '9', 'j');
}

void	test_ft_isdigit(void)
{
	TESTS(assert, ft_isdigit, isdigit, EQ_FLAT, 
		'a', 'b', 'c', '9', '0', '\n', '2', '-', 97);
}

void	test_ft_isalnum(void)
{
	TESTS(assert, ft_isalnum, isalnum, EQ_FLAT, 
		'b', '\123', 'A', 'Z', 'z', '\n', '\t', '9', '\t');
}

void	test_ft_isascii(void)
{
	TESTS(assert, ft_isascii, isascii, EQ_FLAT, 
		-1, 128, 'A', 'Z', 'z', '\n', '\t', '9', '\t');
}

void	test_ft_isprint(void)
{
	TESTS(assert, ft_isprint, isprint, EQ_FLAT, 
		-1, 127, ' ', 'Z', 'z', '\n', '\t', '9', 31);
}

void	test_ft_strlen(void)
{
	TESTS(assert, ft_strlen, strlen, EQ, 
		"25", "", "12345", "abc", 
		"123\0\t1234", 
		"abcdrewffsasfafadsdsaf", 
		"adfsdfasdfasdfas", "ads", "ads");
}

#define mem_test_case(size, d1, d2, ...) size, (d1, __VA_ARGS__), (d2, __VA_ARGS__)
#define dummy_assert(exp1, exp2, cmpf) announce(exp1, "  "); exp2;

void	test_ft_memset(void)
{
	char m1[5] = "1234";
	char m2[5] = "1234";
	char m3[9] = "12345678";
	char m4[9] = "12345678";
	char m5[4] = "\0\0\0";
	char m6[4] = "\0\0\0";
	char m7[1] = "";
	char m8[1] = "";
	char m9[2] = "1";
	char m10[2] = "1";

	// MEM_ASSERT_MULTI(dummy_assert, ft_memset, memset, cmp, cmp_mem_with_msg, 1, 5, (m1, 8, 1), (m2, 8, 1));
	TESTS_MEM(dummy_assert, ft_memset, memset, cmp, cmp_mem_with_msg, 1,
		mem_test_case(5, m1, m2, 8, 1),
		mem_test_case(9, m3, m4, 1, 3),
		mem_test_case(4, m5, m6, '\n', 2),
		mem_test_case(1, m7, m8, 8, 1),
		mem_test_case(2, m9, m10, 8, 1)
	);
}

void	test_ft_bzero(void)
{
	char m1[5] = "1234";
	char m2[5] = "1234";
	char m3[9] = "12345678";
	char m4[9] = "12345678";
	char m5[4] = "\0\0\0";
	char m6[4] = "\0\0\0";
	char m7[1] = "";
	char m8[1] = "";
	char m9[2] = "1";
	char m10[2] = "1";

	//header_message("ft_bzero");
	TESTS_MEM(dummy_assert, ft_bzero, bzero, cmp, cmp_mem_with_msg, 1, 
		mem_test_case(5, m1, m2, 1),
		mem_test_case(9, m3, m4, 3),
		mem_test_case(4, m5, m6, 2),
		mem_test_case(1, m7, m8, 1),
		mem_test_case(2, m9, m10, 1)
	);
}

void	test_ft_memcpy(void)
{
	char tempo[12] = "hello world";
	char tempo2[12] = "hello world";
	char m1[5] = "1234";
	char m2[5] = "1234";
	char m3[9] = "12345678";
	char m4[9] = "12345678";
	char m5[4] = "\0\0\0";
	char m6[4] = "\0\0\0";
	char m7[1] = "";
	char m8[1] = "";
	char m9[2] = "1";
	char m10[2] = "1";
	char *m11;
	char *m12;
	m11 = tempo + 1;
	m12 = tempo2 + 1;
	// char *m13 = (void *)0;
	// char *m14 = (void *)0;
	// char *m15 = (void *)0;

	TESTS_MEM(dummy_assert, ft_memcpy, memcpy, cmp, cmp_mem_with_msg, 1, 
		mem_test_case(5, m1, m2, tempo, 3),
		mem_test_case(9, m3, m4, tempo, 5),
		mem_test_case(4, m5, m6, tempo, 2),
		mem_test_case(1, m7, m8, tempo, 1),
		mem_test_case(2, m9, m10, tempo, 2),
		11, (m11, tempo, 4), (m12, tempo2, 4)
	);
}

void	test_ft_memmove(void)
{
	char src1[12] = "hello world";
	char src2[12] = "hello world";
	char dest1[5] = "1234";
	char dest2[5] = "1234";
	char dest3[9] = "12345678";
	char dest4[9] = "12345678";
	char dest5[4] = "\0\0\0";
	char dest6[4] = "\0\0\0";
	char dest7[1] = "";
	char dest8[1] = "";
	char dest9[2] = "1";
	char dest10[2] = "1";
	char *dest11;
	char *dest12;
	char *src3;
	char *src4;

	dest11 = src1 + 1;
	dest12 = src2 + 1;
	src3 = src1 + 5;
	src4 = src2 + 5;

	TESTS_MEM(dummy_assert, ft_memmove, memmove, cmp, cmp_mem_with_msg, 1,
		mem_test_case(5, dest1, dest2, src1, 3),
		mem_test_case(9, dest3, dest4, src1, 5),
		mem_test_case(4, dest6, dest5, src1, 2),
		mem_test_case(1, dest7, dest8, src1, 1),
		mem_test_case(2, dest9, dest10, src1, 2),
		11, (dest11, src3, 6), (dest12, src4, 6)
	);
}

void	test_ft_strlcpy(void)
{
	char s1[12] = "hello world";
	//char tempo2[12] = "hello world";
	char d1[5] = "\0abc";
	char d2[5] = "\0abc";
	char d3[9] = "12345678";
	char d4[9] = "12345678";
	char d5[16] = "123456789abcde";
	char d6[16] = "123456789abcde";
	// char m7[1] = "";
	// char m8[1] = "";
	// char m9[2] = "1";
	// char m10[2] = "1";
	TESTS_MEM(POLY_TEST_EXP, 
		ft_strlcpy, strlcpy, cmp, 
		cmp_mem_with_msg, 1, 
		mem_test_case(5, d2, d1, s1, 4),
		mem_test_case(9, d4, d3, s1, 4),
		mem_test_case(16, d6, d5, s1, 0)
	);
}

void	test_ft_strlcat(void)
{
	// char s1[12] = "hello world";
	// char d1[5] = "\0abc";
	// char d2[5] = "\0abc";
	// char d3[9] = "12345678";
	// char d4[9] = "12345678";
	// char d5[16] = "123456789abcde";
	// char d6[16] = "123456789abcde";
	char d7[16] = "abcd\0o123456789";
	char d8[16] = "abcd\0o123456789";
	char d9[16] = "abcd\0o123456789";
	char d10[16] = "abcd\0o123456789";
	char d11[16] = "abcd\0o123456789";
	char d12[16] = "abcd\0o123456789";
	TESTS_MEM(POLY_TEST_EXP, ft_strlcat, strlcat, EQ, cmp_mem_with_msg, 1,
		mem_test_case(16, d7, d8, "PPP", 3),
		mem_test_case(16, d9, d10, "PPP", 5),
		mem_test_case(16, d11, d12, "PPP", 6),
		mem_test_case(16, d11, d12, "", 6)
	);
}

void	test_ft_toupper(void)
{
	TESTS(assert, ft_toupper, toupper, EQ, 
		'a', 'b', 'z', 'A', 'Z', ' ');
}

void	test_ft_tolower(void)
{
	TESTS(assert, ft_tolower, tolower, EQ, 
		'a', 'b', 'z', 'A', 'Z', ' ')
}

void	test_ft_strchr(void)
{
	TESTS_MULTI(assert, ft_strchr, strchr, EQ,
		("abc", 'c'),
		("abcd", 'e'),
		("", '1'),
		("\0\0\0", '\0'),
		("teste", 'e'),
		("teste", '\0')
	);
}

void	test_ft_strrchr(void)
{
	TESTS_MULTI(assert, ft_strrchr, strrchr, EQ,
		("cacbc", 'c'),
		("abcd", 'e'),
		("", '1'),
		("\0\0\0", '\0'),
		("teste", 'e'),
		("teste", '\0')
	);
}

void	test_ft_strncmp(void)
{
	TESTS_MULTI(assert, ft_strncmp, strncmp, EQ_FLAT_SIGNED, 
		("abc", "abcd", 3), 
		("", "abc", 4),
		("abc", "", 3),
		("abc", "", 0),
		("abc", "a", 1),
		("\0\0\0", "\0\0p", 3),
		("", "", 0),
		("", "", 1),
		("", "", 6)
	);	
}

void	test_ft_memchr(void)
{
	TESTS_MULTI(assert, ft_memchr, memchr, EQ,
		("acbc", 'c', 2),
		("abcd", 'e', 0),
		("", '1', 1),
		("\0\0\0", '\0', 1)
	);
}

void	test_ft_memcmp(void)
{
	int *x;
	int *y;

	x = (int*) malloc(sizeof(int));
	y = (int*) malloc(sizeof(int));
	
	*x = 15;
	*y = 3;
	TESTS_MULTI(assert, ft_memcmp, memcmp, EQ_FLAT_SIGNED, 
		("abc", "abe", 2),
		("abc", "abe", 3),
		("", "abd", 1),
		("", "", 1),
		("", "", 0),
		(x, y, 3)
	);
	free(x); free(y);
	
}

void	test_ft_strnstr(void)
{
	TESTS_MULTI(assert, ft_strnstr, strnstr, EQ,
		("abcdefg", "cde", 3),
		("abcdefg", "cde", 4),
		("abcdefg", "cde", 5),
		("abcdefg", "cde", 6),
		("", "cde", 3),
		("ab", "cde", 2),
		("abcde", "dea", 6),
		("", "", 1),
		("a", "", 2),
		("a", "", 0),
		("a", "a", 0),
		("", "", 0),
		("", "", 2),
		("", "", 3),
		("\0abcde", "bc", 5)
	);
	// if (!SHORT && VERBOSE)
	// {
	// 	announce(ft_strnstr("", "", 1), "");
	// 	printf("\nstrnstr: %p", strnstr("", "", 1));
	// 	printf("\nft_strnstr: %p", ft_strnstr("", "", 1));

	// 	announce(ft_strnstr("", "", 0), "");
	// 	printf("\nstrnstr: %p", strnstr("", "", 0));
	// 	printf("\nft_strnstr: %p", ft_strnstr("", "", 0));
	// }
}

void	test_ft_atoi(void)
{
	TESTS(assert, ft_atoi, atoi, EQ, 
		"abc", "000001234", "12345", "-123", 
		"2147483647asd", "     -2147483648", "",
		"d1234", "\v\f\t \n \t \r\r\r -42", 
		"a", "0", "-0", "+23", "++42", "--42", "00000000000",
		"-+12323"
	);
}
#define test_mem_free_return(exp1, exp2, args, memsize) cmp_mem_free_with_msg("", exp1 args, exp2 args, memsize, #exp1 #args, #exp2 #args)
#define test_mem_free_both_return(exp1, exp2, args, memsize) cmp_mem_free_both_with_msg("", exp1 args, exp2 args, memsize, #exp1 #args, #exp2 #args)
#define test_mem_return(exp1, exp2, args, memsize) cmp_mem_with_msg("", exp1 args, exp2 args, memsize, #exp1 #args, #exp2 #args)
#define test_mem_free_against_result(exp1, exp2, memsize) cmp_mem_free_with_msg("", exp1, exp2, memsize, #exp1, #exp2)
#define test_mem_against_result(exp1, exp2, memsize) cmp_mem_with_msg("", exp1, exp2, memsize, #exp1, #exp2)
#include <limits.h>
void	test_ft_calloc(void)
{
	header_message("ft_calloc");
	test_mem_free_both_return(ft_calloc, calloc, (0, 0), 0);
	test_mem_free_both_return(ft_calloc, calloc, (1, 0), 0);
	test_mem_free_both_return(ft_calloc, calloc, (1, 1), 1);
	test_mem_free_both_return(ft_calloc, calloc, (1, 8), 8);
	test_mem_free_both_return(ft_calloc, calloc, (2, 15), 30);
	test_mem_free_against_result(ft_calloc(ULLONG_MAX, 2), NULL, 1);
	test_mem_free_against_result(ft_calloc(ULLONG_MAX, ULLONG_MAX), NULL, 1);
}

void	test_ft_strdup(void)
{
	header_message("ft_strdup");
	test_mem_free_both_return(ft_strdup, strdup, ("abcd"), 5);
	test_mem_free_both_return(ft_strdup, strdup, ("abcd"), 5);
	test_mem_free_both_return(ft_strdup, strdup, (""), 1);
	test_mem_free_both_return(ft_strdup, strdup, ("1"), 2);
	test_mem_free_both_return(ft_strdup, strdup, ("\0hello"), 1);
}
void	test_ft_substr(void)
{
	header_message("ft_substr");
	test_mem_free_against_result(ft_substr("abcd", 0, 3), "abc", 4);
	test_mem_free_against_result(ft_substr("abcdefgh", 3, 4), "defg", 5);
	test_mem_free_against_result(ft_substr("", 0, 3), "", 1);
	test_mem_free_against_result(ft_substr("", 5, 3), "", 1);
	test_mem_free_against_result(ft_substr("123456", 45, 3), "", 1);
	test_mem_free_against_result(ft_substr("", 0, 0), "", 1);
}

void	test_ft_strjoin(void)
{
	header_message("ft_strjoin");
	test_mem_free_against_result(ft_strjoin("abcd", ""), "abcd", 5);
	test_mem_free_against_result(ft_strjoin("abcdefgh", "123"), "abcdefgh123", 12);
	test_mem_free_against_result(ft_strjoin("", ""), "", 1);
	test_mem_free_against_result(ft_strjoin("", "abc"), "abc", 4);
}

void	test_ft_strtrim(void)
{
	header_message("ft_strtrim");
	test_mem_free_against_result(ft_strtrim("abcd", ""), "abcd", 5);
	test_mem_free_against_result(ft_strtrim("", "123"), "", 1);
	test_mem_free_against_result(ft_strtrim("a", "1234"), "a", 2);
	test_mem_free_against_result(ft_strtrim("-", "-"), "", 1);
	test_mem_free_against_result(ft_strtrim("1234", "-+"), "1234", 5);
	test_mem_free_against_result(ft_strtrim("----1++++", "-+"), "1", 2);
	
}

#define test_split(exp1, exp2) cmp_str_tab(exp1, exp2, #exp1 " \n\t== " #exp2)


#include "stdlib.h"
#define printstr(x) printf("%s: %s", #x, x)
int	cmp_str_tab(char** t1, char** t2, const char* message)
{
	size_t	i;
	size_t	l1;
	size_t	l2;
	int		result;
	char	*arg1_msg;
	char	*arg2_msg;
	char	*tempo;
	char	*indent = "";
	i = 0;
	result = 1;

	if (!SHORT) printf("\n--------------------------------------------");
	if (t1 == NULL || t2 == NULL){
		result = t1 == t2;
		assert_with_message(result == 1, message);
		POLY_TEST_EXP(t1, t2, EQ);
		return (result);
	}
	while (t1[i] != NULL || t2[i] != NULL)
	{
		if (t1[i] != NULL && t2[i] != NULL && result != 0)
			result = (strcmp(t1[i], t2[i]) == 0);		
		i++;
	}
	if ((t1[i] != NULL && t2[i] == NULL) || (t1[i] == NULL && t2[i] != NULL))
		result = (0);
	assert_with_message(result == 1, message);
	i = 0;
	while (t1[i] != NULL || t2[i] != NULL)
	{
		l1 = ft_strlen(t1[i]) + 1;
		l2 = ft_strlen(t2[i]) + 1;
		tempo = ft_itoa(i);
		arg1_msg = ft_strjoin("1st[", tempo);
		free(tempo);
		tempo = arg1_msg;
		arg1_msg = ft_calloc(ft_strlen(arg1_msg) + 1, sizeof(char));
		memcpy(arg1_msg, tempo, ft_strlen(tempo));
		arg1_msg[ft_strlen(tempo)] = ']';
		free(tempo);
		tempo = ft_itoa(i);
		arg2_msg = ft_strjoin("2nd[", tempo);
		free(tempo);
		tempo = arg2_msg;
		arg2_msg = ft_calloc(ft_strlen(arg2_msg) + 1, sizeof(char));
		memcpy(arg2_msg, tempo, ft_strlen(tempo));
		arg2_msg[ft_strlen(tempo)] = ']';
		free(tempo);
		cmp_mems_with_msg(indent, t1[i], t2[i], l1, l2, arg1_msg, arg2_msg);\
		free(t1[i]);
		free(arg1_msg);
		free(arg2_msg);
		i++;
	}

	printf("%s", indent);
	POLY_TEST_EXP(t1[i], t2[i], EQ);
	free(t1);
	return (result);
}

void	test_ft_split(void)
{
	header_message("ft_split");
	test_split(ft_split("xxxxxxxhello", 'x'), ((char *[]){"hello", NULL}));
	test_split(NULL, NULL);
	test_split(ft_split("", 'x'), ((char *[]){NULL}));
	test_split(ft_split("xxxxxxxxxxxxxxxxx", 'x'), ((char *[]){NULL}));
	//test_split(ft_split("xxxx123xxx345xxx67xx8x9", 'x'), NULL, 6);
	test_split(ft_split("xxxx123xxx345xxx67xx8x9", 'x'), ((char *[]){"123", "345", "67", "8", "9", NULL}));
}

void	test_ft_itoa(void)
{
	header_message("ft_itoa");
	test_mem_free_against_result(ft_itoa(0), "0", 2); 
	test_mem_free_against_result(ft_itoa(1234), "1234", 5); 
	test_mem_free_against_result(ft_itoa(-123), "-123", 5); 
	test_mem_free_against_result(ft_itoa(2147483647), "2147483647", 11); 
	test_mem_free_against_result(ft_itoa(-2147483648), "-2147483648", 12); 
	test_mem_free_against_result(ft_itoa(10000), "10000", 6); 
}

char ftest1(unsigned int i, char c)
{
	return ((char)(c + (char) 1) + (i++ * 0));
}

char ftest2(unsigned int i, char c)
{
	return ((char)(c + (char) 2) + (i++ * 0));
}

void	test_ft_strmapi(void)
{
	header_message("ft_strmapi");
	test_mem_free_against_result(ft_strmapi("abcdef", ftest1), "bcdefg", 7);
	test_mem_free_against_result(ft_strmapi("abcdef", ftest2), "cdefgh", 7);
	test_mem_free_against_result(ft_strmapi("", ftest1), "", 1);
}

void ftest3(unsigned int i, char *c)
{
	*c = (char)(*c + (char) 2) + (i++ * 0);
}

void	test_ft_striteri(void)
{
	char*	test;
	char*	test1;

	test = ft_strdup("hello im test");
	test1 = ft_strdup("12345");
	header_message("ft_striteri");
	if (!SHORT) printf("\n--------------------------------------------");
	print(test);
	announce(ft_striteri(test, ftest3), "");
	test_mem_against_result(test, "jgnnq\"ko\"vguv", 14);

	if (!SHORT) printf("\n--------------------------------------------");
	print(test1);
	announce(ft_striteri(test1, ftest3), "");
	test_mem_against_result(test1, "34567", 6);
	free(test);
	free(test1);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#define BUFFER_SIZE 11

void	test_ft_putchar_fd(void)
{
	
	int	fd_test;
	char *buf;
	int nb_read;
	header_message("ft_putchar_fd");
	
	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putchar_fd('c', fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "c\0\0\0\0\0\0\0\0\0\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);
	unlink(".out.t");

	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putchar_fd('4', fd_test), "");
	announce(ft_putchar_fd('2', fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "42\0\0\0\0\0\0\0\0\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);

	unlink(".out.t");
}

void	test_ft_putstr_fd(void)
{
	
	int	fd_test;
	char *buf;
	int nb_read;
	header_message("ft_putstr_fd");
	
	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putstr_fd("hello 42", fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "hello 42\0\0\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);
	unlink(".out.t");

	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putstr_fd("^_^", fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "^_^\0\0\0\0\0\0\0\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);

	unlink(".out.t");
}

void	test_ft_putendl_fd(void)
{
	
	int	fd_test;
	char *buf;
	int nb_read;
	header_message("ft_putendl_fd");
	
	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putendl_fd("hello 42", fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "hello 42\n\0\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);
	unlink(".out.t");

	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putendl_fd("^_^", fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "^_^\n\0\0\0\0\0\0\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);

	unlink(".out.t");
}

void	test_ft_putnbr_fd(void)
{
	
	int	fd_test;
	char *buf;
	int nb_read;
	header_message("ft_putnbr_fd");
	
	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putnbr_fd(-2147483648, fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "-2147483648", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);
	unlink(".out.t");

	if (!SHORT) printf("\n--------------------------------------------");
	buf = ft_calloc(BUFFER_SIZE + 1, 1);
	fd_test = open(".out.t", O_WRONLY | O_CREAT, 0644);
	announce(ft_putnbr_fd(2147483647, fd_test), "");
	close(fd_test);

	fd_test = open(".out.t", O_RDONLY, 0644);
	nb_read = read(fd_test, buf, BUFFER_SIZE);
	if(!(nb_read != -1))
		return;
	test_mem_against_result(buf, "2147483647\0", BUFFER_SIZE + 1);
	close(fd_test);
	free(buf);

	unlink(".out.t");
}


void	test_all(void)
{
test_ft_isalpha();
test_ft_isdigit();
test_ft_isalnum();
test_ft_isascii();
test_ft_isprint();
test_ft_strlen();
test_ft_memset();
test_ft_bzero();
test_ft_memcpy();
test_ft_memmove();
test_ft_strlcpy();
test_ft_strlcat();
test_ft_toupper();
test_ft_tolower();
test_ft_strchr();
test_ft_strrchr();
test_ft_strncmp();
test_ft_memchr();
test_ft_memcmp();
test_ft_strnstr();
test_ft_atoi();
test_ft_calloc();
test_ft_strdup();
test_ft_substr();
test_ft_strjoin();
test_ft_strtrim();
test_ft_split();
test_ft_itoa();
test_ft_strmapi();
test_ft_striteri();
test_ft_putchar_fd();
test_ft_putstr_fd();
test_ft_putendl_fd();
test_ft_putnbr_fd();
}

void	test_func(const char* func_name)
{
if(!strcmp(func_name, "ft_isalpha")) test_ft_isalpha();
if(!strcmp(func_name, "ft_isdigit")) test_ft_isdigit();
if(!strcmp(func_name, "ft_isalnum")) test_ft_isalnum();
if(!strcmp(func_name, "ft_isascii")) test_ft_isascii();
if(!strcmp(func_name, "ft_isprint")) test_ft_isprint();
if(!strcmp(func_name, "ft_strlen")) test_ft_strlen();
if(!strcmp(func_name, "ft_memset")) test_ft_memset();
if(!strcmp(func_name, "ft_bzero")) test_ft_bzero();
if(!strcmp(func_name, "ft_memcpy")) test_ft_memcpy();
if(!strcmp(func_name, "ft_memmove")) test_ft_memmove();
if(!strcmp(func_name, "ft_strlcpy")) test_ft_strlcpy();
if(!strcmp(func_name, "ft_strlcat")) test_ft_strlcat();
if(!strcmp(func_name, "ft_toupper")) test_ft_toupper();
if(!strcmp(func_name, "ft_tolower")) test_ft_tolower();
if(!strcmp(func_name, "ft_strchr")) test_ft_strchr();
if(!strcmp(func_name, "ft_strrchr")) test_ft_strrchr();
if(!strcmp(func_name, "ft_strncmp")) test_ft_strncmp();
if(!strcmp(func_name, "ft_memchr")) test_ft_memchr();
if(!strcmp(func_name, "ft_memcmp")) test_ft_memcmp();
if(!strcmp(func_name, "ft_strnstr")) test_ft_strnstr();
if(!strcmp(func_name, "ft_atoi")) test_ft_atoi();
if(!strcmp(func_name, "ft_calloc")) test_ft_calloc();
if(!strcmp(func_name, "ft_strdup")) test_ft_strdup();
if(!strcmp(func_name, "ft_substr")) test_ft_substr();
if(!strcmp(func_name, "ft_strjoin")) test_ft_strjoin();
if(!strcmp(func_name, "ft_strtrim")) test_ft_strtrim();
if(!strcmp(func_name, "ft_split")) test_ft_split();
if(!strcmp(func_name, "ft_itoa")) test_ft_itoa();
if(!strcmp(func_name, "ft_strmapi")) test_ft_strmapi();
if(!strcmp(func_name, "ft_striteri")) test_ft_striteri();
if(!strcmp(func_name, "ft_putchar_fd")) test_ft_putchar_fd();
if(!strcmp(func_name, "ft_putstr_fd")) test_ft_putstr_fd();
if(!strcmp(func_name, "ft_putendl_fd")) test_ft_putendl_fd();
if(!strcmp(func_name, "ft_putnbr_fd")) test_ft_putnbr_fd();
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
