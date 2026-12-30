#include "test.h"

int main()
{
	ASSERT(131585, (int)8590066177);
	ASSERT(513, (short)8590066177);
	ASSERT(1, (char)8590066177);
	ASSERT(1, (long)1);
	ASSERT(0, (long)&*(int *)0);
	ASSERT(513, ({ int x=512; *(char *)&x=1; x; }));
	ASSERT(5, ({ int x=5; long y=(long)&x; *(int*)y; }));

	ASSERT(513, (short)(long)8590066177);

	(void)1;

	ASSERT(-1, (char)255);
	ASSERT(-1, (signed char)255);
	ASSERT(255, (unsigned char)255);
	ASSERT(-1, (short)65535);
	ASSERT(65535, (unsigned short)65535);
	ASSERT(-1, (int)0xffffffff);
	ASSERT(0xffffffff, (unsigned)0xffffffff);

	// u32 -> u64
	ASSERT(1, ({ unsigned x = 0; (unsigned long)(x - 1U) == 0xffffffffUL; }));
	// u32 -> i64
	ASSERT(1, ({ unsigned x = 1; (long)(x << 31) == 0x80000000L; }));

	ASSERT(1, -1<1);
	ASSERT(0, -1<(unsigned)1);

	ASSERT(1, ({char x = -1; unsigned char y = 1; x < y; }));
	ASSERT(1, ({short x = -1; unsigned short y = 1; x < y; }));
	ASSERT(0, ({int x = -1; unsigned int y = 1; x < y; }));
	ASSERT(0, ({long x = -1; unsigned long y = 1; x < y; }));
	ASSERT(1, ({long x = -1; unsigned long y = 1; x > y; }));
	ASSERT(0, ({int x = -1; unsigned long y = 1; x < y; }));
	ASSERT(1, ({int x = -1; long y = 1; x < y; }));

	ASSERT(254, (char)127+(char)127);
	ASSERT(65534, (short)32767+(short)32767);
	ASSERT(-1, -1>>1);
	ASSERT(-1, (unsigned long)-1);
	ASSERT(2147483647, ((unsigned)-1)>>1);
	ASSERT(-50, (-100)/2);
	ASSERT(2147483598, ((unsigned)-100)/2);
	ASSERT(9223372036854775758, ((unsigned long)-100)/2);
	ASSERT(0, ((long)-1)/(unsigned)100);
	ASSERT(-2, (-100)%7);
	ASSERT(2, ((unsigned)-100)%7);
	ASSERT(6, ((unsigned long)-100)%9);

	ASSERT(65535, (int)(unsigned short)65535);
	ASSERT(65535, ({ unsigned short x = 65535; x; }));
	ASSERT(65535, ({ unsigned short x = 65535; (int)x; }));

	ASSERT(-1, ({ typedef short T; T x = 65535; (int)x; }));
	ASSERT(65535, ({ typedef unsigned short T; T x = 65535; (int)x; }));

	ASSERT(0, (_Bool)0.0);
	ASSERT(1, (_Bool)0.1);
	ASSERT(0, ({ double x = 0.0; (_Bool)x; }));
	ASSERT(1, ({ double x = -0.5; (_Bool)x; }));
	ASSERT(0, ({ float x = -0.0f; (_Bool)x; }));
	ASSERT(1, ({ float x = 0.5f; (_Bool)x; }));
	ASSERT(0, ({ long double x = 0.0L; (_Bool)x; }));
	ASSERT(1, ({ long double x = 0.5L; (_Bool)x; }));
	ASSERT(3, (char)3.0);
	ASSERT(1000, (short)1000.3);
	ASSERT(3, (int)3.99);
	ASSERT(2000000000000000, (long)2e15);
	ASSERT(3, (float)3.5);
	ASSERT(5, (double)(float)5.5);
	ASSERT(3, (float)3);
	ASSERT(3, (double)3);
	ASSERT(3, (float)3L);
	ASSERT(3, (double)3L);

	pass();
	return 0;
}
