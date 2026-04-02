#include"header.h"
dt *hdptr;
rx rx1;
char s[35];
void read_file();
void rx_string();
void file_attend();
int main()
{
	read_file();
	while(1)
	{

		printf("scan your id\n");
		int serial_port = open("/dev/ttyUSB0", O_RDWR);

		// Create new termios struct, we call it 'tty' for convention
		struct termios tty;

		// Read in existing settings, and handle any error
		if(tcgetattr(serial_port, &tty) != 0) {
			printf("Error %i from tcgetattr: %s\n", errno, strerror(errno));
			return 1;
		}

		tty.c_cflag &= ~PARENB; // Clear parity bit, disabling parity (most common)
		tty.c_cflag &= ~CSTOPB; // Clear stop field, only one stop bit used in communication (most common)
		tty.c_cflag &= ~CSIZE; // Clear all bits that set the data size 
		tty.c_cflag |= CS8; // 8 bits per byte (most common)
		tty.c_cflag &= ~CRTSCTS; // Disable RTS/CTS hardware flow control (most common)
		tty.c_cflag |= CREAD | CLOCAL; // Turn on READ & ignore ctrl lines (CLOCAL = 1)

		tty.c_lflag &= ~ICANON;
		tty.c_lflag &= ~ECHO; // Disable echo
		tty.c_lflag &= ~ECHOE; // Disable erasure
		tty.c_lflag &= ~ECHONL; // Disable new-line echo
		tty.c_lflag &= ~ISIG; // Disable interpretation of INTR, QUIT and SUSP
		tty.c_iflag &= ~(IXON | IXOFF | IXANY); // Turn off s/w flow ctrl
		tty.c_iflag &= ~(IGNBRK|BRKINT|PARMRK|ISTRIP|INLCR|IGNCR|ICRNL); // Disable any special handling of received bytes

		tty.c_oflag &= ~OPOST; // Prevent special interpretation of output bytes (e.g. newline chars)
		tty.c_oflag &= ~ONLCR; // Prevent conversion of newline to carriage return/line feed
		// tty.c_oflag &= ~OXTABS; // Prevent conversion of tabs to spaces (NOT PRESENT ON LINUX)  // tty.c_oflag &= ~OXTABS; // Prevent conversion of tabs to spaces (NOT PRESENT ON LINUX)
		// tty.c_oflag &= ~ONOEOT; // Prevent removal of C-d chars (0x004) in output (NOT PRESENT ON LINUX)

		tty.c_cc[VTIME] = 10;    // Wait for up to 1s (10 deciseconds), returning as soon as any data is received.
		tty.c_cc[VMIN] = 100;

		// Set in/out baud rate to be 9600
		cfsetispeed(&tty, B9600);
		cfsetospeed(&tty, B9600);

		// Save tty settings, also checking for error
		if (tcsetattr(serial_port, TCSANOW, &tty) != 0) {
			printf("Error %i from tcsetattr: %s\n", errno, strerror(errno));
			return 1;
		}

		// Write to serial port
		// unsigned char msg[50] ={'v','e','c','t','o','r','\n'};
		// write(serial_port, msg, sizeof(msg));
		// int i;
		// usleep(100);
		// Allocate memory for read buffer, set size according to your needs
		char read_buf [256];

		// Normally you wouldn't do this memset() call, but since we will just receive
		// ASCII data for this example, we'll set everything to 0 so we can
		// call printf() easily.
		memset(&read_buf, '\0', sizeof(read_buf));

		// Read bytes. The behaviour of read() (e.g. does it block?,
		// how long does it block for?) depends on the configuration
		// settings above, specifically VMIN and VTIME
		int num_bytes = read(serial_port, &read_buf, sizeof(read_buf));

		// n is the number of bytes read. n may be 0 if no bytes were received, and can also be -1 to signal an error.
		if (num_bytes < 0) {
			printf("Error reading: %s", strerror(errno));
			return 1;
		}
			printf("%s\n",read_buf);
		//	close(serial_port);
		// char s[35];
		strcpy(s,read_buf);
		rx_string();
		file_attend();

	}
}





void rx_string()
{
	int i,j,k;
	for(i=0,j=0,k=0;s[i];i++)
	{
		if(i<12)
		{
			rx1.rf[j++]=s[i];
		}
		else if(i<19)
		{
			rx1.rf[j]='\0';
			if(s[i]!='m')
				rx1.time[k++]=s[i];
			else
			{
				rx1.time[k++]='m';
				rx1.time[k]='\0';
				j=0;
			}
		}
		else
			rx1.date[j++]=s[i];
	}
	rx1.date[j]='\0';
}


void file_attend()
{

	FILE *dp;
	int flag=0;
	dp=fopen("attend","a");
	dt *p=hdptr;
	while(p)
	{
		if(strcmp(p->rfid,rx1.rf)==0)
		{
			flag=1;

			if(p->flag==0)
			{
				fprintf(dp,"%s %s in %s %s",p->empid,p->name,rx1.time,rx1.date);
			}
			else
			{
				fprintf(dp,"%s %s out %s %s",p->empid,p->name,rx1.time,rx1.date);
			}
			p->flag^=1;
			fclose(dp);
			break;
		}
		p=p->next;
	}
	if(flag==0)
		printf("id not found\n");
	else
		printf("done\n");
}



void read_file()
{
	FILE *fp;
	fp=fopen("data","r");
	while(1)
	{
		dt *new;
		if(fgetc(fp)!=EOF)
		{
			fseek(fp,-1,SEEK_CUR);
			new=malloc(sizeof(dt));
			fscanf(fp,"%s %s %s",new->name,new->rfid,new->empid);
			new->flag=0;
			new->next=hdptr;
			hdptr=new;
		}
		else
		{
			break;
		}
	}
}
