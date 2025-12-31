// helloxv6.c ( ) 사용자 프로그램 예시
#include "types.h"	//기본 자료형 정의
#include "stat.h"	//파일 상태 관련 구조체/함수
#include "user.h"	//사용자 프로그램이 커널 시스템콜을 호출할 수 있도록 제공되는 헤더
int main(int argc, char *argv[]) {
	int res = hello_number(5);	//시스템콜 hello_number호출
	printf(1, "hello_number(5) returned %d\n", res);	//1 : 표준출력(stdout)
	// : 추가 테스트 음수 인자 호출 예시
	 int res2 = hello_number(-7);
	 printf(1, "hello_number(-7) returned %d\n", res2);
	exit();	//프로그램 종료
}
