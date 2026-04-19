CC = g++
CFLAGS = -Wall -Werror -pedantic -std=c++20

all: s21_containers.a

clean:
	rm -rf *.a *.o 
	rm -rf s21_test
	rm -rf logs
	rm -rf logs_vector

	
s21_containers.a:
	$(CC) $(CFLAGS) -c -lgtest_main s21_list/test_list.cpp s21_map/test_unit.cpp s21_queue/test_queue.cpp s21_set/test_set.cpp s21_stack/test_stack.cpp s21_vector/test_unit.cpp 
	ar rcs s21_containers.a *.o  
	ranlib s21_containers.a
	rm *.o


gcov_report:
	mkdir -p logs
	$(CC) $(CFLAGS) -fprofile-arcs -ftest-coverage s21_list/test_list.cpp s21_map/test_unit.cpp s21_queue/test_queue.cpp s21_set/test_set.cpp s21_stack/test_stack.cpp  \
	-lgtest -lgtest_main -lpthread \
	-lcheck -lm -lsubunit -o logs/gcov
	./logs/gcov
	gcovr --html-details -o logs/index.html --exclude s21_BRTree/s21_BRTree.tpp --exclude s21_BRTree/TreeIterator.tpp
	rm logs/*.gcda logs/*.gcno logs/gcov


gcov_report_vector:
	mkdir -p logs_vector
	$(CC) $(CFLAGS) -fprofile-arcs -ftest-coverage s21_vector/test_unit.cpp  \
	-lgtest -lgtest_main -lpthread \
	-lcheck -lm -lsubunit -o logs_vector/gcov
	./logs_vector/gcov
	gcovr --html-details -o logs_vector/index.html --exclude s21_vector/test_unit.cpp 
	rm logs_vector/*.gcda logs_vector/*.gcno logs_vector/gcov


test: s21_containers.a
	$(CC) $(CFLAGS) -lgtest_main s21_list/test_list.cpp s21_map/test_unit.cpp s21_queue/test_queue.cpp s21_set/test_set.cpp s21_stack/test_stack.cpp s21_vector/test_unit.cpp s21_containers.a \
	-L/usr/lib -lgtest -lgtest_main -lpthread \
	-lcheck -lm -lsubunit -o s21_test
	./s21_test


rebuild: clean s21_containers.a 


check_style:
	cp ../materials/linters/.clang-format .
	clang-format -n s21_BRTree/*.tpp s21_BRTree/*.h s21_list/*.tpp s21_list/*.h s21_list/*.cpp s21_map/*.tpp s21_map/*.h s21_map/*.cpp s21_queue/*.tpp s21_queue/*.h s21_queue/*.cpp s21_set/*.tpp s21_set/*.h s21_set/*.cpp s21_stack/*.tpp s21_stack/*.h s21_stack/*.cpp s21_vector/*.tpp s21_vector/*.h s21_vector/*.cpp


set_style:
	cp ../materials/linters/.clang-format .
	clang-format -i s21_BRTree/*.tpp s21_BRTree/*.h s21_list/*.tpp s21_list/*.h s21_list/*.cpp s21_map/*.tpp s21_map/*.h s21_map/*.cpp s21_queue/*.tpp s21_queue/*.h s21_queue/*.cpp s21_set/*.tpp s21_set/*.h s21_set/*.cpp s21_stack/*.tpp s21_stack/*.h s21_stack/*.cpp s21_vector/*.tpp s21_vector/*.h s21_vector/*.cpp


valgrind:
	valgrind --tool=memcheck --leak-check=yes --leak-check=full --show-leak-kinds=all --track-origins=yes ./s21_test


