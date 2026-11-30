#include <windows.h>
#include <mmsystem.h>

extern "C" {
extern int win32_timer_count;
unsigned long __cdecl _beginthread(void(__cdecl* start)(void*), unsigned stack, void* arg);
void __cdecl _endthread(void);
}

class Timer;
typedef void (*TimerCallback)(Timer* timer);

class Timer {
public:
    Timer();
    ~Timer();
    void Set(int interval, int sleep, void* context, TimerCallback callback);
    int Start();
    void Pause();
    static void ThreadProc(void* arg);

    int paused;
    int busy;
    int running;
    unsigned long thread;
    int field_10;
    int alive;
    TimerCallback callback;
    void* context;
    int interval;
    int sleep;
};

Timer::Timer()
{
    unsigned long h;

    paused = 1;
    busy = 0;
    running = 1;
    thread = 0;
    alive = 0;
    callback = 0;
    interval = 1000;
    sleep = 10;
    win32_timer_count++;
    h = _beginthread(ThreadProc, 0, this);
    if (h != (unsigned long)-1) {
        thread = h;
        while (alive == 0) {
            SleepEx(1, FALSE);
        }
    }
}

Timer::~Timer()
{
    Pause();
    if (alive != 0) {
        paused = 1;
        running = 0;
        while (alive != 0) {
            Sleep(1);
        }
    }
    win32_timer_count--;
}

void Timer::Set(int interval, int sleep, void* context, TimerCallback callback)
{
    Pause();
    this->interval = interval;
    this->sleep = sleep;
    this->context = context;
    this->callback = callback;
}

int Timer::Start()
{
    if (callback == 0) {
        return 1;
    }
    Pause();
    paused = 0;
    return 1;
}

void Timer::Pause()
{
    paused = 1;
    if (alive != 0) {
        while (busy != 0) {
            SleepEx(1, FALSE);
        }
    }
}

void Timer::ThreadProc(void* arg)
{
    Timer* t;
    int last2;
    int now;

    t = (Timer*)arg;
    t->alive = 1;
    last2 = timeGetTime();
    while (t->running != 0) {
        now = timeGetTime();
        while (now - last2 < t->interval) {
            Sleep(t->sleep);
            now = timeGetTime();
        }
        last2 += t->interval;
        if (now - last2 > t->interval * 32) {
            last2 = now - t->interval;
        }
        if (t->paused == 0 && t->callback != 0) {
            t->busy = 1;
            t->callback(t);
            t->busy = 0;
        }
    }
    t->alive = 0;
    _endthread();
}
