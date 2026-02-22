#include "myheader.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfx.h>
using namespace std;
int main(int argc,char* argv[])
{
    int n,h,d;

cin>>n>>h>>d;
    Uint32 SDL_flags=SDL_INIT_VIDEO | SDL_INIT_TIMER;
    Uint32 WND_flags=SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN_DESKTOP;
    SDL_Window* m_Window;
    SDL_Renderer* m_Renderer;
    SDL_Init(SDL_flags);
    SDL_CreateWindowAndRenderer(
    1920,480,
    WND_flags,
    &m_Window,
    &m_Renderer
    );
    SDL_RaiseWindow(m_Window);
    SDL_DisplayMode DM;
    SDL_GetCurrentDisplayMode(0,&DM);
    int W=DM.w;
    int H=DM.h;

SDL_SetRenderDrawColor(m_Renderer,0,0,0,255);
    SDL_RenderClear(m_Renderer);
    SDL_RenderPresent(m_Renderer);



    int i=0,x0;double y0;
    double z=d/180.0*M_PI;
    int r=2;double dx=-2*cos(z),dy=-2*sin(z);
    x0=W-r;
    y0=H-2*r-((H-2*r)/1000.0*h);
    while(i<=n)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                return 0;
        }


        filledEllipseRGBA(m_Renderer, x0, y0,r,r, 255, 255, 255, 255);
        SDL_RenderPresent(m_Renderer);
        SDL_Delay(10);
        filledEllipseRGBA(m_Renderer, x0, y0,r,r, 255, 255, 255, 255);
        x0+=dx;
        y0+=dy;
    bool hit=false;
    if(x0<=r||x0>=W-r)
    {
        hit=true;
        dx=-dx;
    }
    if(y0<=r||y0>=H-r)
    {
        hit=true;
        dy=-dy;
    }
    if (hit)
        i++;


    }


    SDL_Event *e = new SDL_Event();
    while(e->type != SDL_KEYDOWN)
        SDL_PollEvent(e);



    SDL_DestroyWindow( m_Window );
    SDL_DestroyRenderer( m_Renderer );
    SDL_Quit();
    return 0;
}
