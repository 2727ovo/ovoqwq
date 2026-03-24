#include <time.h>

void timeToString(time_t t, char* pBuf) {
	struct tm timeInfo = { 0 };
	struct tm* pTimeInfo = &timeInfo;
	localtime_s(pTimeInfo, &t);
	strftime(pBuf, 20, "%Y-%m-%d %H:%M:%S", pTimeInfo);
}