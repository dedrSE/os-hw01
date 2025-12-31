struct stat;
struct rtcdate;
//커널(sysproc.c)과 유저 프로그램(psinfo.c)이 동일한 레이아웃을 보장하기 위해 선언
struct procinfo {	// #1-3
	int pid;	//대상 PID
	int ppid;	//부모 PID
	int state;	//enum procstate 값
	int sz;		//메모리 크기(바이트)
	char name[16];	//프로세스 이름
};

// system calls
int fork(void);
int exit(void) __attribute__((noreturn));
int wait(void);
int pipe(int*);
int write(int, const void*, int);
int read(int, void*, int);
int close(int);
int kill(int);
int exec(char*, char**);
int open(const char*, int);
int mknod(const char*, short, short);
int unlink(const char*);
int fstat(int fd, struct stat*);
int link(const char*, const char*);
int mkdir(const char*);
int chdir(const char*);
int dup(int);
int getpid(void);
char* sbrk(int);
int sleep(int);
int uptime(void);
int hello_number(int n);	// #1-2(5)사용자 프로그램에서 시스템 콜 호출할 수 있도록 프로토타입선언
int get_procinfo(int pid, struct procinfo *uinfo);	//#1-3

// ulib.c
int stat(const char*, struct stat*);
char* strcpy(char*, const char*);
void *memmove(void*, const void*, int);
char* strchr(const char*, char c);
int strcmp(const char*, const char*);
void printf(int, const char*, ...);
char* gets(char*, int max);
uint strlen(const char*);
void* memset(void*, int, uint);
void* malloc(uint);
void free(void*);
int atoi(const char*);
