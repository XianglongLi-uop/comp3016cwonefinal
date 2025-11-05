#include <easyx.h>
#include "gameloop.h"
#include "scene.h"

void gameLoop(struct scene *s, int fps)
{
    timeBeginPeriod(1);
    //  Start time, end time
    LARGE_INTEGER startCount, endCount, F;
    QueryPerformanceFrequency(&F);

    //  cycle ends
    bool isLoopOver = false;

    BeginBatchDraw();
    while (1)
    {
        //  Get start
        QueryPerformanceCounter(&startCount);

        //  window clear
        cleardevice();
        
        //  graph
        s->draw(s);

        //  data
        s->update(s);

        //  over
        if (s->isQuit(s))
            break;

        //  make sure whether to quit
        QueryPerformanceCounter(&endCount);

        //  get the ending count
        long long elapse = (endCount.QuadPart - startCount.QuadPart)
            / F.QuadPart * 1000000;
        while (elapse < 1000000 / fps)
        {
            Sleep(1);
            
            // Processing messages
            ExMessage msg;
            bool isOk = peekmessage(&msg, EX_MOUSE);
            if (isOk == true)
            {
                s->control(s, &msg);
            }

            //   Retrieve the end time again
            QueryPerformanceCounter(&endCount);
            //   update
            elapse = (endCount.QuadPart - startCount.QuadPart)
                * 1000000 / F.QuadPart;
        }

        //  draw
        FlushBatchDraw();

        //  end
        if (isLoopOver == true)
            break;
    }
    EndBatchDraw();
    timeEndPeriod(1);
}