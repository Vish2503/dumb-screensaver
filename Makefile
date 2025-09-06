dvd: dvd.c
	gcc dvd.c -o dvd -include signal.h -include stdio.h -include sys/ioctl.h -include stdlib.h -include unistd.h