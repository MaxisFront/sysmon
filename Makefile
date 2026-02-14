sysmon: src/main.c src/memory.c src/uptime.c src/cpu.c
	gcc -Wall -Wextra -Iinclude \
		src/main.c src/memory.c src/uptime.c src/cpu.c \
		-o sysmon

clean:
	rm -f sysmon