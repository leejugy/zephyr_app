/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <stdint.h>

#define HELLOW_SECTION_REGISTER(func) __attribute__((section("hellow_init"))) void (*func##_section_init)(void) = func

void hellow_init1(void)
{
	printf("\x1b[31mhellow1\x1b[0m\r\n");
} 
HELLOW_SECTION_REGISTER(hellow_init1);

void hellow_init2(void)
{
	printf("\x1b[32mhellow2\x1b[0m\r\n");	
}
HELLOW_SECTION_REGISTER(hellow_init2);

void hellow_init3(void)
{
	printf("\x1b[33mhellow3\x1b[0m\r\n");
}
HELLOW_SECTION_REGISTER(hellow_init3);

void hellow_init4(void)
{
	printf("\x1b[34mhellow4\x1b[0m\r\n");
}
HELLOW_SECTION_REGISTER(hellow_init4);

extern void(*__start_hellow_init[])(void);
extern void(*__stop_hellow_init[])(void);

int main(void)
{
	printf("Hello World! %s\n", CONFIG_BOARD_TARGET);
	void (**func)(void) = NULL;
	uint32_t *i = 0;

	for (func = __start_hellow_init; func < __stop_hellow_init; func++) {
		(*func)();
	}

	printf("Sdram Test\r\n");

	for (i = (void *)0xc0000000; (uint32_t)i < (0xc0000000 + 1024 * 1024 * 32); i++) {
		*i = 33333333;
	}

	for (i = (void *)0xc0000000; (uint32_t)i < (0xc0000000 + 1024 * 1024 * 32); i++) {
		if (*i != 33333333) {
			printf("invalid\r\n");
			return -1;
		}
	}

	printf("OK\r\n");
	return 0;
}
