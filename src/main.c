#include "include/main.h"
#include "include/raylib.h"
#include <stdbool.h>
#include <stdint.h>


typedef int32_t i32;
typedef float f32;
typedef double f64;

#define GRAVITY 2
#define SCREEN_HEIGHT 360
#define SCREEN_WIDTH  640 

typedef struct
{
	Vector2 pos;
	f32 radius;
}Bird;


typedef struct
{
	Rectangle top, bottom;
}Pipe;


typedef struct
{
	Bird bird;
	Pipe pipes[10];
	i32 score;
}GameState;


void render_bird( Bird * bird )
{
	DrawCircle( bird->pos.x, bird->pos.y, bird->radius, YELLOW );
	return;
}


i32 vert_spacing = 130;
i32 spacing = 220;

void generate_pipes( Pipe * pipes, i32 count )
{
	i32 width = 50;
	i32 height = SCREEN_HEIGHT;

	i32 x = 640 / 2;  
	//int randValue = GetRandomValue(-8, 5);
	for( i32 i = 0; i < count; i++ )
	{
		int space_y_pos = GetRandomValue( vert_spacing, SCREEN_HEIGHT );
		// generate pos;
		pipes[i].top.x = x + i * spacing;
		pipes[i].bottom.x = x + i * spacing;

	
		pipes[i].top.y = space_y_pos - vert_spacing - SCREEN_HEIGHT;
		pipes[i].bottom.y = space_y_pos;
		
		pipes[i].top.width = width;
		pipes[i].bottom.width = width;
	
		pipes[i].top.height = height;
		pipes[i].bottom.height = height;

	}
	return;
}

void render_pipes( Pipe * pipes, i32 count )
{
	for( i32 i = 0; i < count ; i++  )
	{
		DrawRectangleRec( pipes[i].top, GREEN);
		DrawRectangleRec( pipes[i].bottom, GREEN );
	}
	return;
}

void generate_pipe( Pipe * pipes, i32 count, i32 i )
{
	i32 x;
	if( i == 0 )
		x = pipes[count - 1].top.x;
	else 
		x = pipes[i - 1].top.x;
	
	int space_y_pos = GetRandomValue( vert_spacing, SCREEN_HEIGHT );	
	pipes[i].top.x = x + spacing;
	pipes[i].bottom.x = x + spacing;
	pipes[i].top.y = space_y_pos - vert_spacing - SCREEN_HEIGHT;
	pipes[i].bottom.y = space_y_pos;
	return;
}


void move_pipes( GameState * state,  Pipe * pipes, i32 count )
{
	for( i32 i = 0; i < count ; i++  )
	{
		pipes[i].top.x -= 1;
		pipes[i].bottom.x -= 1;
	}
	for( i32 i = 0; i < count ; i++  )
		if( pipes[i].top.x <= 0 )
		{
			generate_pipe( pipes, count, i);
			state->score++;
		}
	return;
}

void move_bird( Bird * bird )
{
	static i32 momentum = 0;
	if( momentum > 0 ) momentum -= 1;
	bird->pos.y -= momentum;
	bird->pos.y += GRAVITY;
	if( IsKeyPressed(KEY_SPACE ) )
		momentum = 10;
	return;
}

bool is_bird_touching_pipe( Bird * bird, Pipe * pipes, i32 count )
{
	for( i32 i = 0; i < count ; i++  )
	{
		if( CheckCollisionCircleRec(  bird->pos, bird->radius, pipes[i].top ) || CheckCollisionCircleRec(  bird->pos, bird->radius, pipes[i].bottom ) )
			return true;
		if( bird->pos.y - bird->radius <= 0 || bird->pos.y + bird->radius >= SCREEN_HEIGHT )
			return true;
	}
	return false;
}




i32 init( GameState * state )
{
	state->bird = (Bird){ .radius = 25, .pos = (Vector2){.x = 50, .y = 50 } };
	generate_pipes( state->pipes, 10 );
	state->score = 0;
	return 0;
}


i32 main()
{
	GameState state;
	InitWindow( SCREEN_WIDTH, SCREEN_HEIGHT, "just a window!");
	SetTargetFPS( 60 );
	init( &state );
	while( !WindowShouldClose() )
	{
		BeginDrawing();
		ClearBackground( SKYBLUE );
		render_bird( &state.bird );
		move_pipes( &state, state.pipes, 10 );
		render_pipes( state.pipes, 10 );
		move_bird( &state.bird );
	  DrawText(TextFormat("Score: %i", state.score ), 20, 20, 20, BLACK);
		
		if( is_bird_touching_pipe( &state.bird, state.pipes, 10 ) )
			init( &state );

		EndDrawing();
	}
	CloseWindow();
	return 0;
}
