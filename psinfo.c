// psinfo.c
#include "types.h"
#include "stat.h"
#include "user.h"

//프로세스 상태를 문자열로 변환하는 함수
static char* s2str(int s){
	/*
	 * 0 : 사용되지 않음
	 * 1 : 생성 중
	 * 2 : sleep 상태
	 * 3 : 실행 가능
	 * 4 : 실행 중
	 * 5 : 좀비 상태
	 */
	switch(s){
		case 0: return "UNUSED"; case 1: return "EMBRYO";
		case 2: return "SLEEPING"; case 3: return "RUNNABLE";
		case 4: return "RUNNING"; case 5: return "ZOMBIE";
	} 
	return "UNKNOWN";
}

int main(int argc, char *argv[]){
	struct procinfo info;	//프로세스 정보를 담은 user.h에 정의된  구조체
	int pid = (argc >= 2) ? atoi(argv[1]) : 0; // pid 입력값 argv[1] 또는 0(자기자신)
	//구현
	if(get_procinfo(pid, &info)){				//입력받은 pid값을 보내고 info에 저장받아온다. 
		printf(1, "psinfo: failed (pid=%d)\n", pid);	//정보가 없으면 pid 조회실패 출력
		exit();						//프로그램 종료
	}

	//가져온 정보 출력	
	printf(1, "PID=%d PPID=%d STATE=%s SZ=%d NAME=%s\n",
		info.pid, info.ppid, s2str(info.state), info.sz, info.name);
	exit();
}
