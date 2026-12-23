#include "shl/shl-defs.h"
#include "nn.h"
#include "include/main.h"
#include "include/raylib.h"

#define GRAVITY       2
#define SCREEN_HEIGHT 360
#define SCREEN_WIDTH  640 

#define GENERATION_COUNT 16
#define CHOSEN_COUNT     4

typedef struct {
  Vector2 pos;
  f32 radius;
  i32 score;
  bool alive;
  NN nn;
} Bird;

typedef struct {
  Rectangle top, bottom;
} Pipe;

typedef struct {
  Bird birds[GENERATION_COUNT];
  Pipe pipes[10];
  u32 alive;
} GameState;

static u64 layer_lens[] = { 3, 4, 1 };

void render_bird(Bird *bird) {
  DrawCircle(bird->pos.x, bird->pos.y, bird->radius, YELLOW);
  return;
}

i32 vert_spacing = 130;
i32 spacing = 220;

void generate_pipes(Pipe *pipes, i32 count) {
  i32 width = 50;
  i32 height = SCREEN_HEIGHT;

  i32 x = 640 / 2;  
  for (i32 i = 0; i < count; ++i) {
    i32 space_y_pos = GetRandomValue( vert_spacing, SCREEN_HEIGHT );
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

void render_pipes(Pipe * pipes, i32 count) {
  for (i32 i = 0; i < count; ++i) {
    DrawRectangleRec(pipes[i].top, GREEN);
    DrawRectangleRec(pipes[i].bottom, GREEN);
  }
  return;
}

void generate_pipe( Pipe * pipes, i32 count, i32 i ) {
  i32 x;
  if (i == 0)
    x = pipes[count - 1].top.x;
  else 
    x = pipes[i - 1].top.x;

  i32 space_y_pos = GetRandomValue(vert_spacing, SCREEN_HEIGHT);
  pipes[i].top.x = x + spacing;
  pipes[i].bottom.x = x + spacing;
  pipes[i].top.y = space_y_pos - vert_spacing - SCREEN_HEIGHT;
  pipes[i].bottom.y = space_y_pos;
  return;
}


void move_pipes(GameState *state, Pipe *pipes, i32 count) {
  for (i32 i = 0; i < count; ++i) {
    pipes[i].top.x -= 1;
    pipes[i].bottom.x -= 1;
  }
  for (i32 i = 0; i < count; ++i) {
    if (pipes[i].top.x <= 0) {
      generate_pipe(pipes, count, i);
      for (u32 i = 0; i < GENERATION_COUNT; ++i)
        state->birds[i].score += 1;
    }
  }
  return;
}

void move_bird(Bird *bird, Pipe *first_pipe) {
  static i32 momentum = 0;
  if( momentum > 0 ) momentum -= 1;
  bird->pos.y -= momentum;
  bird->pos.y += GRAVITY;
  f32 inputs[3] = {
    bird->pos.y,
    first_pipe->bottom.x,
    first_pipe->bottom.y,
  };
  f32 *output = nn_forward(&bird->nn, inputs);
  if (output[0] >= 0.5)
    momentum = 10;
  return;
}

bool is_bird_touching_pipe(Bird *bird, Pipe *pipes, i32 count) {
  for (i32 i = 0; i < count; ++i) {
    if (CheckCollisionCircleRec(bird->pos, bird->radius, pipes[i].top) || CheckCollisionCircleRec(bird->pos, bird->radius, pipes[i].bottom))
      return true;
    if (bird->pos.y - bird->radius <= 0 || bird->pos.y + bird->radius >= SCREEN_HEIGHT)
      return true;
  }
  return false;
}

i32 init(GameState *state) {
  for (i32 i = 0; i < GENERATION_COUNT; ++i) {
    state->birds[i] = (Bird) {
      .radius = 25,
      .pos = { .x = 50, .y = 50 },
      .score = 0,
      .alive = true,
      .nn = nn_make(ARRAY_LEN(layer_lens), layer_lens, nn_sigmoid),
    };
  }
  generate_pipes(state->pipes, 10);
  state->alive = GENERATION_COUNT;
  return 0;
}

i32 main() {
  GameState state;
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "just a window!");
  SetTargetFPS(60);
  init(&state);
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    move_pipes(&state, state.pipes, 10);
    render_pipes(state.pipes, 10);

    for (u32 i = 0; i < GENERATION_COUNT; ++i) {
      if (state.birds[i].alive) {
        render_bird(state.birds + i);
        move_bird(state.birds + i, state.pipes);
        if (is_bird_touching_pipe(state.birds + i, state.pipes, 10)) {
          state.birds[i].alive = false;
          state.alive -= 1;
        }
      }
    }

    if (state.alive == 0)
      init(&state);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}
