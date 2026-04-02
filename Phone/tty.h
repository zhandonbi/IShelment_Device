#ifndef  __TTY_H__
#define __TTY_H__


#include <sys/types.h>                                                  
#include <sys/stat.h>                                                      
#include <fcntl.h>                                                       
#include <termios.h>                                                    
#include <stdio.h>    
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define COM "/dev/ttyUSB2"

static int fd2;
static struct termios oldtio,newtio;

//==============================================================
int tty_end()
{
  	tcsetattr(fd2,TCSANOW,&oldtio);	 	/* restore old modem setings */
//  	tcsetattr(0,TCSANOW,&oldstdtio); 	/* restore old tty setings */
  	close(fd2);
}
//==============================================================
int tty_read(char *buf,int nbytes)
{
	return read(fd2,buf,nbytes);
}
//==============================================================
void tty_flush()
{
	tcflush(fd2, TCIFLUSH);
}
int tty_write(const char *buf,int nbytes)
{
	int i;
	char temp[100];
	strcpy(temp,buf);
	for(i=0; i<nbytes; i++) {
		write(fd2,&temp[i],1);
		usleep(200);
	}
	return tcdrain(fd2);
}

//==============================================================
int tty_writecmd(char *buf,int nbytes)
{
	int i;
	for(i=0; i<nbytes; i++) {
		write(fd2,&buf[i],1);
		usleep(200);
	}
	write(fd2,"\r",1);
	usleep(300000);
	return tcdrain(fd2);
}

//==============================================================
int tty_init(int baud2)
{
	fd2 = open(COM, O_RDWR); //| O_NONBLOCK);//
	printf("PhoneINIT\n\n\n\n");
	if (fd2 <0) {
	    	perror(COM);
			printf("EROOOOOOOOOOOOR\n\n\n\n");
	    	exit(-1);
  	}
	
  	tcgetattr(fd2,&oldtio); /* save current modem settings */
	bzero(&newtio, sizeof(newtio)); 

	newtio.c_cflag = baud2 | /*CRTSCTS |*/ CS8 /*| CLOCAL | CREAD */;
	newtio.c_iflag = IGNPAR | ICRNL; 
	newtio.c_oflag = 0; 
	newtio.c_lflag = ICANON;

	 newtio.c_cc[VINTR]    = 0;     /* Ctrl-c */  
	 newtio.c_cc[VQUIT]    = 0;     /* Ctrl-\ */ 
	 newtio.c_cc[VERASE]   = 0;     /* del */ 
	 newtio.c_cc[VKILL]    = 0;     /* @ */ 
	 newtio.c_cc[VEOF]     = 4;     /* Ctrl-d */ 
	 newtio.c_cc[VTIME]    = 0;     /* 不使用分割字元组的计时器 */ 
	 newtio.c_cc[VMIN]     = 1;     /* 在读取到 1 个字元前先停止 */ 
	 newtio.c_cc[VSWTC]    = 0;     /* '\0' */ 
	 newtio.c_cc[VSTART]   = 0;     /* Ctrl-q */  
	 newtio.c_cc[VSTOP]    = 0;     /* Ctrl-s */ 
	 newtio.c_cc[VSUSP]    = 0;     /* Ctrl-z */ 
	 newtio.c_cc[VEOL]     = 0;     /* '\0' */ 
	 newtio.c_cc[VREPRINT] = 0;     /* Ctrl-r */ 
	 newtio.c_cc[VDISCARD] = 0;     /* Ctrl-u */ 
	 newtio.c_cc[VWERASE]  = 0;     /* Ctrl-w */ 
	 newtio.c_cc[VLNEXT]   = 0;     /* Ctrl-v */ 
	 newtio.c_cc[VEOL2]    = 0;     /* '\0' */ 


 	tcflush(fd2, TCIFLUSH);
	tcsetattr(fd2,TCSANOW,&newtio);/*set attrib	  */

	return 0;
}

#endif