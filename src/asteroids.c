#include <SDL3/SDL.h>

#include <SDL3/SDL_stdinc.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_W 800
#define WINDOW_H 600

#define SHIP_POINTS 5
#define SHIP_SPEED 100
#define SHIP_ROTATION_SPEED (SDL_PI_F / 3)

#define BULLET_SPEED 500;

#define ASTEROID_POINTS 8

typedef struct vec2f
{
    float x, y;
} vec2f;

typedef struct Ship
{
    vec2f pos;
    vec2f vel;
    float dir;
} Ship;

typedef struct Bullet
{
    vec2f pos;
    float dir;
    bool flying;
} Bullet;

typedef struct Asteroid
{
    vec2f pos;
    float dir;
    float rotation;
    float rotSpeed;
    int size;
    bool flying;
    SDL_FPoint points[ASTEROID_POINTS];
} Asteroid;

typedef enum asteroidSize
{
    SMOL,
    BIG,
    SMOL_SIZE = 20,
    BIG_SIZE = 40
} asteroidSize;

const SDL_FPoint shipPoints[SHIP_POINTS] = 
{
    {0, -30},
    {20, 20},
    {0, 10},
    {-20, 20},
    {0, -30}
};

void createAsteroidPoints(Asteroid* asteroid)
{
    for(int i = 0; i < ASTEROID_POINTS; i++)
    {
        int pointOffset;
        if(asteroid->size == BIG) pointOffset = rand() % 10 + BIG_SIZE;
        else pointOffset = rand() % 10 + SMOL_SIZE;

        asteroid->points[i].x = pointOffset * SDL_sin(i * ((SDL_PI_D * 2) / (ASTEROID_POINTS - 1)));
        asteroid->points[i].y = pointOffset * -SDL_cos(i * ((SDL_PI_D * 2) / (ASTEROID_POINTS - 1)));
        if(i == ASTEROID_POINTS - 1)
        {
            asteroid->points[i].x = asteroid->points[0].x;
            asteroid->points[i].y = asteroid->points[0].y;
        }
    }
}

int main()
{
    srand(time(0));

    SDL_Init(SDL_INIT_VIDEO || SDL_INIT_EVENTS);

    SDL_Window* window = SDL_CreateWindow("Assteroids", WINDOW_W, WINDOW_H, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    int gameLevel = 0;
    int maxLevel = 10;
    bool levelCleared = true;

    Ship ship;
    ship.pos.x = WINDOW_W / 2;
    ship.pos.y = WINDOW_H / 2;
    ship.vel.x = 0;
    ship.vel.y = 0;
    ship.dir = 0;

    const int bulletCount = 3;
    Bullet bullets[bulletCount];
    int currentBullet = 0;

    const int asteroidCount = maxLevel * 3;
    Asteroid asteroids[asteroidCount];
    for(int i = 0; i < asteroidCount; i++)
    {
        // asteroids[i].pos.x = rand() % WINDOW_W;
        // asteroids[i].pos.y = rand() % WINDOW_H;
        // asteroids[i].dir = rand() / 4;
        // asteroids[i].rotation = 0;
        // asteroids[i].rotSpeed = rand() % 4 - 2;
        if(i < maxLevel) asteroids[i].size = BIG;
        else asteroids[i].size = SMOL;
        asteroids[i].flying = false;

        createAsteroidPoints(&asteroids[i]);
    }

    float dt = 0;
    Uint64 dtTimer = SDL_GetTicks();
    Uint64 frameTimer = SDL_GetTicks();
    Uint64 fpsTimer = SDL_GetTicks();
    int fpsCounter = 0;
    int fps = 0;

    bool upPressed = false;
    bool leftPressed = false;
    bool rightPressed = false;

    bool running = true;
    while (running)
    {
        dt = (float) (SDL_GetTicks() - dtTimer) / 1000;
        dtTimer = SDL_GetTicks();

        SDL_Delay(2);

        SDL_Event event;
        while(SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_KEY_DOWN:
                if(event.key.key == SDLK_UP)
                {
                    upPressed = true;
                }
                if(event.key.scancode == SDL_SCANCODE_LEFT)
                {
                    leftPressed = true;
                }
                if(event.key.scancode == SDL_SCANCODE_RIGHT)
                {
                    rightPressed = true;
                }
                if(event.key.scancode == SDL_SCANCODE_SPACE)
                {
                    if(!bullets[currentBullet].flying)
                    {
                        bullets[currentBullet].dir = ship.dir;
                        bullets[currentBullet].flying = true;
                        bullets[currentBullet].pos.x = (shipPoints[0].x * SDL_cos(ship.dir) - shipPoints[0].y * SDL_sin(ship.dir)) + ship.pos.x;
                        bullets[currentBullet].pos.y = (shipPoints[0].y * SDL_cos(ship.dir) + shipPoints[0].x * SDL_sin(ship.dir)) + ship.pos.y;
                        currentBullet++;
                        if(currentBullet == bulletCount)
                        {
                            currentBullet = 0;
                        }
                    }
                }
                break;
            case SDL_EVENT_KEY_UP:
                if(event.key.scancode == SDL_SCANCODE_UP)
                {
                    upPressed = false;
                }
                if(event.key.scancode == SDL_SCANCODE_LEFT)
                {
                    leftPressed = false;
                }
                if(event.key.scancode == SDL_SCANCODE_RIGHT)
                {
                    rightPressed = false;
                }
                break;
            }
        }

        if(upPressed)
        {
            ship.vel.x += 500 * dt * SDL_sin(ship.dir);
            ship.vel.y += 500 * dt * -SDL_cos(ship.dir);
        }
        else
        {
            if(ship.vel.x > 0) ship.vel.x -= 50 * dt;
            if(ship.vel.x < 0) ship.vel.x += 50 * dt;
            if(ship.vel.y > 0) ship.vel.y -= 50 * dt;
            if(ship.vel.y< 0) ship.vel.y += 50 * dt;
        }
        if(leftPressed)
        {
            ship.dir -= 3 * dt;
        }
        if(rightPressed)
        {
            ship.dir += 3 * dt;
        }

        if(ship.pos.x < 0) ship.pos.x = WINDOW_W ;
        if(ship.pos.x > WINDOW_W) ship.pos.x = 0;
        if(ship.pos.y < 0) ship.pos.y = WINDOW_H ;
        if(ship.pos.y > WINDOW_H) ship.pos.y = 0;

        ship.pos.x += ship.vel.x * dt;
        ship.pos.y += ship.vel.y * dt;


        for(int i = 0; i < bulletCount; i++)
        {
            if(!bullets[i].flying) continue;
            bullets[i].pos.x += 1000 * dt * SDL_sin(bullets[i].dir);
            bullets[i].pos.y += 1000 * dt * -SDL_cos(bullets[i].dir);

            if(bullets[i].pos.x < 0 || bullets[i].pos.x > WINDOW_W || bullets[i].pos.y < 0 || bullets[i].pos.y > WINDOW_H )
            {
                bullets[i].flying = false;
            }
        }

        for(int i = 0; i < asteroidCount; i++)
        {
            if(!asteroids[i].flying) continue;
            asteroids[i].pos.x += 100 * dt * SDL_sin(asteroids[i].dir);
            asteroids[i].pos.y += 100 * dt * -SDL_cos(asteroids[i].dir);
            asteroids[i].rotation += asteroids[i].rotSpeed * dt;

            if(asteroids[i].pos.x < 0) asteroids[i].pos.x = WINDOW_W ;
            if(asteroids[i].pos.x > WINDOW_W) asteroids[i].pos.x = 0;
            if(asteroids[i].pos.y < 0) asteroids[i].pos.y = WINDOW_H ;
            if(asteroids[i].pos.y > WINDOW_H) asteroids[i].pos.y = 0;

            if(asteroids[i].flying == BIG)
            {
                if(ship.pos.x > asteroids[i].pos.x - BIG_SIZE &&
                ship.pos.x < asteroids[i].pos.x + BIG_SIZE &&
                ship.pos.y > asteroids[i].pos.y - BIG_SIZE &&
                ship.pos.y < asteroids[i].pos.y + BIG_SIZE &&
                asteroids[i].flying)
                {
                    running = false;
                }
            }
            else
            {
                if(ship.pos.x > asteroids[i].pos.x - SMOL_SIZE &&
                ship.pos.x < asteroids[i].pos.x + SMOL_SIZE &&
                ship.pos.y > asteroids[i].pos.y - SMOL_SIZE &&
                ship.pos.y < asteroids[i].pos.y + SMOL_SIZE &&
                asteroids[i].flying)
                {
                    running = false;
                }
            }

            for(int j = 0; j < bulletCount; j++)
            {
                if(asteroids[i].size == BIG)
                {
                    if(bullets[j].pos.x > asteroids[i].pos.x - BIG_SIZE &&
                    bullets[j].pos.x < asteroids[i].pos.x + BIG_SIZE &&
                    bullets[j].pos.y > asteroids[i].pos.y - BIG_SIZE &&
                    bullets[j].pos.y < asteroids[i].pos.y + BIG_SIZE &&
                    bullets[j].flying && asteroids[i].flying)
                    {
                        asteroids[i].flying = false;
                        bullets[j].flying = false;

                        for(int k = 1; k <= 2; k++)
                        {
                            asteroids[i + maxLevel * k].pos.x = asteroids[i].pos.x;
                            asteroids[i + maxLevel * k].pos.y = asteroids[i].pos.y;
                            asteroids[i + maxLevel * k].flying = true;
                            asteroids[i + maxLevel * k].dir = rand() / SDL_PI_D;
                            asteroids[i + maxLevel * k].rotation = 0;
                            asteroids[i + maxLevel * k].rotSpeed = rand() % 4 - 2;
                        }
                    }
                }
                else
                {
                    if(bullets[j].pos.x > asteroids[i].pos.x - SMOL_SIZE &&
                    bullets[j].pos.x < asteroids[i].pos.x + SMOL_SIZE &&
                    bullets[j].pos.y > asteroids[i].pos.y - SMOL_SIZE &&
                    bullets[j].pos.y < asteroids[i].pos.y + SMOL_SIZE &&
                    bullets[j].flying && asteroids[i].flying)
                    {
                        asteroids[i].flying = false;
                        bullets[j].flying = false;
                    }
                }
                // float BulletPosXSquared =SDL_pow(bullets[j].pos.x, 2);
                // float BulletPosYSquared =SDL_pow(bullets[j].pos.y, 2);
                // float AsteroidPosXSquared =SDL_pow(asteroids[i].pos.x, 2);
                // float AsteroidPosYSquared =SDL_pow(asteroids[i].pos.y, 2);

                // float A = SDL_max(BulletPosXSquared, AsteroidPosXSquared) - SDL_min(BulletPosXSquared, AsteroidPosXSquared);
                // float B = SDL_max(BulletPosYSquared, AsteroidPosYSquared) - SDL_min(BulletPosYSquared, AsteroidPosYSquared);
                
                // float C = SDL_sqrt(A + B);

                // if(asteroids[i].size == BIG && C < 40)
                // {
                //     asteroids[i].flying = false;
                //     bullets[j].flying = false;
                // }
                // if(asteroids[i].size == SMOL && C < 15)
                // {
                //     asteroids[i].flying = false;
                //     bullets[j].flying = false;
                // }
            }
        }

        levelCleared = true;
        for(int i = 0; i < asteroidCount; i++)
        {
            if(asteroids[i].flying)
            {
                levelCleared = false;
            }
        }

        if(levelCleared)
        {
            gameLevel++;
            levelCleared = false;
            if(gameLevel > maxLevel) running = false;

            for(int i = 0; i < gameLevel; i++)
            {
                switch(rand() % 4)
                {
                case 0:
                    asteroids[i].pos.x = 0;
                    asteroids[i].pos.y = rand() % WINDOW_H;
                    break;
                case 1:
                    asteroids[i].pos.x = WINDOW_W;
                    asteroids[i].pos.y = rand() % WINDOW_H;
                    break;
                case 2:
                    asteroids[i].pos.x = rand() % WINDOW_W;
                    asteroids[i].pos.y = 0;
                    break;
                case 3:
                    asteroids[i].pos.x = rand() % WINDOW_W;
                    asteroids[i].pos.y = WINDOW_H;
                    break;
                }

                asteroids[i].flying = true;
                asteroids[i].dir = rand() / 4;
                asteroids[i].rotation = 0;
                asteroids[i].rotSpeed = rand() % 4 - 2;
            }
        }

        printf("levelcleared: %b, gamelevel: %i | ", levelCleared, gameLevel);
        for(int i = 0; i < asteroidCount; i++)
        {
            printf("%b ", asteroids[i].flying);
        }
        printf("\n");

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_FPoint shipRenderPoints[SHIP_POINTS];
        for(int i = 0; i < SHIP_POINTS; i++)
        {
            shipRenderPoints[i].x = (shipPoints[i].x * SDL_cos(ship.dir) - shipPoints[i].y * SDL_sin(ship.dir)) + ship.pos.x;
            shipRenderPoints[i].y = (shipPoints[i].y * SDL_cos(ship.dir) + shipPoints[i].x * SDL_sin(ship.dir)) + ship.pos.y;
        }
        SDL_RenderLines(renderer, shipRenderPoints, SHIP_POINTS);

        for(int i = 0; i < bulletCount; i++)
        {
            if(!bullets[i].flying) continue;
            SDL_FRect bulletRect;
            bulletRect.w = 3;
            bulletRect.h = 3;
            bulletRect.x = bullets[i].pos.x - 1;
            bulletRect.y = bullets[i].pos.y - 1;
            SDL_RenderFillRect(renderer, &bulletRect);
        }

        SDL_FPoint asteroidRenderPoints[ASTEROID_POINTS];

        for(int i = 0; i < asteroidCount; i++)
        {
            if(!asteroids[i].flying) continue;
            for(int j = 0; j < ASTEROID_POINTS; j++)
            {
                asteroidRenderPoints[j].x = (asteroids[i].points[j].x * SDL_cos(asteroids[i].rotation) - asteroids[i].points[j].y * SDL_sin(asteroids[i].rotation)) + asteroids[i].pos.x;
                asteroidRenderPoints[j].y = (asteroids[i].points[j].y * SDL_cos(asteroids[i].rotation) + asteroids[i].points[j].x * SDL_sin(asteroids[i].rotation)) + asteroids[i].pos.y;
            }
            SDL_RenderLines(renderer, asteroidRenderPoints, ASTEROID_POINTS);
        }

        SDL_SetRenderScale(renderer, 2, 2);
        SDL_RenderDebugTextFormat(renderer, 0, 0, "FPS: %i", fps);
        SDL_RenderDebugTextFormat(renderer, 100, 0, "LEVEL: %i", gameLevel);
        SDL_SetRenderScale(renderer, 1, 1);

        SDL_RenderPresent(renderer);

        fpsCounter++;

        if(SDL_GetTicks() - fpsTimer >= 1000)
        {
            fps = fpsCounter;
            fpsCounter = 0;
            fpsTimer = SDL_GetTicks();
        }
    }

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
}
