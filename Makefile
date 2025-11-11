
NAME=libft.a
ROOT=.
CODEDIRS=$(ROOT)
INCDIRS=$(ROOT)
TEST=.test.c
TESTP=.testp

TESTB=.testb.c
TESTBP=.testbp
PWD=.tests

GREEN=\033[38;5;118m
LORANGE=\033[38;5;216m
LGREEN=\033[38;5;115m
LPINK=\033[38;5;225m
YELLOW=\033[38;5;220m
RED=\033[38;5;197m
BLUE=\033[38;5;45m
PURPLE=\033[38;5;63m
PINK=\033[38;5;207m
BLACK=\033[38;5;0m
BG_GREEN=\033[48;5;82m
BG_RED=\033[48;5;197m
GREY=\033[38;5;8m
BOLD=\033[1m
DEFAULT=\033[0m
CHECKMARK=\xE2\x9C\x93

CC=cc
DEPFLAGS=-MP -MD # generate dependency files (for headers support)
CFLAGS=-g -Wall -Werror -Wextra $(foreach D, $(INCDIRS), -I$(D))

CBONUS=$(foreach D, $(CODEDIRS), $(wildcard $(D)/ft_lst*.c))
CFILES=$(filter-out $(CBONUS), $(foreach D, $(CODEDIRS), $(wildcard $(D)/*.c)))
OBJECTS=$(CFILES:.c=.o) # pattern substitution
DEPFILES=$(CFILES:.c=.d)
OBONUS=$(CBONUS:.c=.o)
DBONUS=$(CBONUS:.c=.d)
PARENT_DIR=$(dir $(CURDIR))

all: test

test: $(TESTP)
	@printf "$(BLUE)"
	norminette || true
	@sleep 0.5
	@printf "$(DEFAULT)"

	@printf "$(YELLOW)"
	@echo "Running tests"
	@printf "$(DEFAULT)"
	@$(ROOT)/$(TESTP)
	@echo ""

testb: $(TESTBP)
	@printf "$(BLUE)"
	norminette || true
	@sleep 0.5
	@printf "$(DEFAULT)"

	@printf "$(YELLOW)"
	@echo "Running tests"
	@printf "$(DEFAULT)"
	@$(ROOT)/$(TESTBP)
	@echo ""

$(TESTP): $(NAME) $(TEST) .for_each_tests.h .config.h
	@echo
	@printf "$(PURPLE)"
	@echo "compiling tests..."
	@printf "$(DEFAULT)"
	@$(CC) $(CFLAGS) $(CURDIR)/$(TEST) -o $@ -lbsd -l:$(NAME) -L$(PARENT_DIR)

$(TESTBP): $(NAME) $(TESTB) bonus .for_each_tests.h .config.h
	@echo
	@printf "$(PURPLE)"
	@echo "compiling tests..."
	@printf "$(DEFAULT)"
	@$(CC) $(CFLAGS) $(CURDIR)/$(TESTB) -o $@ -lbsd -l:$(NAME) -L$(PARENT_DIR)

bonus:
	@cd .. && make -f ./Makefile bonus

$(NAME): ../Makefile
	@cd .. && make -f ./Makefile

preproc: $(TEST)
	$(CC) $(CFLAGS) -E $<

clean:
	rm -rf $(TESTP)
	rm -rf $(TESTBP)