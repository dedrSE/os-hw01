#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
//spinlock 구조체 정의담긴 파일
#include "spinlock.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// 과제#1 - 2(2) 
// 입력 읽고 커널 콘솔에 메시지를 출력하고 *2값 반환
//커널에서 실제로 동작할 시스템 콜 핸들러 함수
int
sys_hello_number(void) {
	int n;
	if(argint(0, &n) < 0)	//사용자로부터 전달된 첫 번째 인자(n)을 읽음
		return -1;	//인자를 받지 못하면 -1 리턴
	cprintf("Hello, xv6! Your number is %d\n", n);	//커널 출력 함수
	return n*2;		// 사용자 프로그램으로 전달
}

//과제 #1 - 3
//(커널 쪽 레이아웃도 동일하게 선언)
struct k_procinfo {
	int pid;
	int ppid;
	int state;
	uint sz;
	char name[16];
};

//proc.c에 정의되어있는 ptable extern으로 선언하여 참조
extern struct {
  struct spinlock lock;		//프로세스 테이블을 보호하기 위한 spinlock , acquire, release로 사용
  struct proc proc[NPROC];	//모든 프로세스 배열
} ptable;

int sys_get_procinfo(void) {
	int pid;	//조회 대상 pid
	char *uaddr;	//유저 버퍼 시작 주소
	struct proc *p, *t;		//p : 순회용, t : target
	struct k_procinfo kinfo;	//커널에서 채운 뒤 유저로 복사할 proc info

	if(argint(0, &pid) < 0) return -1;	//입력받은 pid값 없는 경우 -1
						//argint > 0번째 인자를 pid에 저장.
	if(argptr(1, &uaddr, sizeof(struct k_procinfo)) < 0) return -1;	//1번째 인자를 유저 공간 포인터로 해석
									//해당 주소가 size만큼 접근 가능한지 검증 후 uaddr에 저장, 실패시 -1
									//커널에서는 유저 공간에 곧장 쓸 수 없으므로 검증 과정 거침
	acquire(&ptable.lock);		//안전하게 프로세스 정보 읽기위해 락 획득
	if(pid <= 0) t = myproc();	//0보다 작거나 같으면 호출자 자신의 struct proc을 반환
	else {
		t = 0;
		//특정 pid 찾기 위한 순회 시작
		for(p = ptable.proc; p < &ptable.proc[NPROC]; p++)
			if(p->pid == pid) { t = p; break; }
	}
	//타깃이 없거나 UNUSED 상태면 실패 및 락 해제
	if(t == 0 || (t->state == UNUSED)) { release(&ptable.lock); return -1; }

	//구현부분 - 대상 프로세스의 정보를 kinfo에 채우기
	kinfo.pid	= t->pid;
	kinfo.ppid	= (t->parent) ? t->parent->pid : 0;	// init 등 부모 없을 수 있음
	kinfo.state	= (int)t->state;			// enum -> int로 저장
	kinfo.sz	= t->sz;
	safestrcpy(kinfo.name, t->name, sizeof(kinfo.name));	// 커널 안전 문자열 복사

	//락 해제
	release(&ptable.lock);

	//유저 공간으로 복사
	//pgdir : 페이지 디렉터리(페이지 테이블 최상위) 프로세스 가상주소->물리주소 매핑 정보
	//pgdir을 사용해서 uddr로 구조체를 전송 , 실패시 -1
	if(copyout(myproc()->pgdir, (uint)uaddr, (void*)&kinfo, sizeof(kinfo)) < 0)
		return -1;
	return 0;
}
