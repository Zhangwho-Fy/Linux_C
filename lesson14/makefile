.PHONY:all
all:testcpp.exe test.exe
testcpp.exe:test.cc
	@g++ -o $@ $^
test.exe:test.c
	@gcc -o $@ $^ -std=c99
.PHONY:clean
clean:
	@rm -f test.exe testcpp.exe
