/*
 * opiealarm of the np1501: sets the alarm of the real time clock from /Settings/resumeat.
 *
 *  Reconstruction of the vendor's program, which replaces the code of opiealarm.c (Opie 1.2.0,
 *  Robert Griebl): it sets the clock and the alarm once and ends; it knows no options.
 *  Kept but never called: set_alarm_or_exit, check_if_running, fork_with_pidfile (their names
 *  are not in the binary, but for "check_if_running" in a text).
 */

#include <stdio.h>
#include <linux/rtc.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

#define PIDFILE		"/Settings/opiealarm.pid"
#define TIMEFILE	"/Settings/resumeat"

/* The vendor's kernel: switches the wake-up by the alarm on. */
#define RTC_ALM_ON	_IO('p', 0x13)

/* %d on the device; a 64-bit time_t needs %ld. Both are constants, the code does not change. */
#define TIME_FMT	(sizeof(time_t) == sizeof(int) ? "%d" : "%ld")

static int rtc_fd = -1;

int fork_with_pidfile(void)
{
	FILE *fp;
	pid_t pid;

	pid = fork();
	if (pid > 0)
		exit(0);
	else if (pid < 0) {
		perror("forking failed");
		return 0;
	}
	fp = fopen(PIDFILE, "w");
	if (fp) {
		fprintf(fp, "%d", getpid());
		fclose(fp);
		close(0);
		setpgid(0, 0);
		return 1;
	}
	perror(PIDFILE);
	return 0;
}

int check_if_running(void)
{
	FILE *fp;
	pid_t pid;
	int running = 0;

	printf("------------------check_if_running---------------------- \n");
	fp = fopen(PIDFILE, "r");
	if (fp) {
		if (fscanf(fp, "%d", &pid) == 1)
			running = (kill(pid, SIGUSR2) == 0);
		fclose(fp);
	}
	return running;
}

int set_alarm_time(void)
{
	time_t alarm, now;
	struct tm tm, rtc, set;
	struct rtc_time alr;
	struct rtc_wkalrm wake;
	FILE *fp;
	int n, diff;
	time_t rtct;

	time(&now);
	gmtime(&now);
	memset(&rtc, 0, sizeof(rtc));
	if (ioctl(rtc_fd, RTC_RD_TIME, &rtc) < 0) {
		perror("ioctl RTC_RD_TIME");
		return 1;
	}
	rtct = mktime(&rtc);
	diff = now - rtct;
	if (diff < -3 || diff > 3) {
		set = *gmtime(&now);
		if (ioctl(rtc_fd, RTC_SET_TIME, &set) < 0) {
			perror("ioctl RTC_SET_TIME");
			return 1;
		}
	}

	fp = fopen(TIMEFILE, "r");
	if (!fp) {
		perror("Opening resume time file");
		return 1;
	}
	n = fscanf(fp, TIME_FMT, &alarm);
	fclose(fp);
	if (n != 1) {
		fprintf(stderr, "Could not interpret resume time file\n");
		return 1;
	}

	printf(" =========== np1x00 alarm time set is %s\n", asctime(gmtime(&alarm)));
	if (alarm == 0) {
		printf("========================  no alarm set !!!!! \n");
		if (ioctl(rtc_fd, RTC_AIE_OFF) < 0) {
			perror("ioctl RTC_AIE_OFF");
			return 1;
		}
		return 0;
	}

	tm = *gmtime(&alarm);
	alr.tm_sec = tm.tm_sec;
	alr.tm_min = tm.tm_min;
	alr.tm_hour = tm.tm_hour;
	alr.tm_mday = tm.tm_mday;
	alr.tm_mon = tm.tm_mon;
	alr.tm_year = tm.tm_year;
	alr.tm_wday = tm.tm_wday;
	printf("### set Wake alarm %d-%d-%d %02d:%02d:%02d  ###\n", alr.tm_year + 1900, alr.tm_mon + 1,
	       alr.tm_mday, alr.tm_hour, alr.tm_min, alr.tm_sec);
	if (ioctl(rtc_fd, RTC_AIE_ON) < 0) {
		perror("ioctrl- RTC_AIE_ON");
		close(rtc_fd);
		return 0;
	}
	if (ioctl(rtc_fd, RTC_ALM_SET, &alr) < 0) {
		perror("ioctrl- RTC_ALM_SET");
		close(rtc_fd);
		return 0;
	}
	printf(" ===========================================\n");
	if (ioctl(rtc_fd, RTC_ALM_ON) < 0) {
		perror("ioctrl- RTC_ALM_ON");
		close(rtc_fd);
		return 0;
	}
	wake.enabled = 1;
	wake.time = alr;
	if (ioctl(rtc_fd, RTC_WKALM_SET, &wake) < 0) {
		perror("---ioctrl- RTC_WKALM_SET");
		close(rtc_fd);
		return 0;
	}
	return 0;
}

void set_alarm_or_exit(int sig)
{
	if (set_alarm_time()) {
		unlink(PIDFILE);
		exit(1);
	}
}

int main(int argc, char **argv)
{
	if (geteuid() != 0) {
		fprintf(stderr, "You need root priviledges to run opiealarm.");
		return 2;
	}
	rtc_fd = open("/dev/rtc", O_RDWR);
	if (rtc_fd < 0) {
		perror("Could not open /dev/rtc");
		return 4;
	}
	if (set_alarm_time())
		return 5;
	return 0;
}
