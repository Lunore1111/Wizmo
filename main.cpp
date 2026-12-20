#include<raylib.h>
#include<vector>

int score = 0;

typedef struct
{

Texture2D texture;
Rectangle dest_rect;
// Vector2D vel;

}sprite;

void move_fireball(sprite* fireball)
{
    // fireball->vel.x = 0.0;
   if(IsKeyDown(KEY_F))
   { 
    //  fireball.vel.x = 50.0;
     fireball->dest_rect.x += (50.0 * GetFrameTime());
   }
    
 //   fireball->dest_rect.x += (50.0 * GetFrameTime());
}

void check_collision(sprite* fireball,sprite* monster)
{ 
  if(CheckCollisionRecs(fireball->dest_rect,monster->dest_rect))
  {
     score += 50;
  }
  
}

int main()
{



InitWindow(800,600,"Wizmo");

Texture2D wizard_tex = LoadTexture("res/wizard.png");
Texture2D fireball_tex = LoadTexture("res/fireball.png");
Texture2D monster_tex = LoadTexture("res/monster.png");

sprite wizard = (sprite)
{
  .texture = wizard_tex,
  .dest_rect = (Rectangle)
  {
    .x = 50.0,
    .y = 100.0,
    .width = 100.0,
    .height = 100.0
  }
};

sprite fireball = (sprite)
{
  .texture = fireball_tex,
  .dest_rect = (Rectangle)
  {
    .x = 115.0,
    .y = 80.0,
    .width = 50.0,
    .height = 100.0
  }
};

sprite monster = (sprite)
{
  .texture = monster_tex,
  .dest_rect = (Rectangle)
  {
    .x = 600.0,
    .y = 80.0,
    .width = 50.0,
    .height = 100.0
  }
};




while(!WindowShouldClose())
{

  // UPDATE SECTION  
  
 move_fireball(&fireball);
 check_collision(&fireball,&monster);

  BeginDrawing();
   

  // draw score

  DrawText(TextFormat("Score : %d",score),50,50,20,RED);

  // wizard draw 
  DrawTexturePro(
      wizard.texture,
      (Rectangle)
      {
        .x = 0.0,
        .y = 0.0,
        .width = static_cast<float>(wizard.texture.width),
        .height = static_cast<float>(wizard.texture.height)
      },
      wizard.dest_rect,
      {0,0},
      0,
      RAYWHITE
      );


  // fireball draw 
  DrawTexturePro(
      fireball.texture,
      (Rectangle)
      {
        .x = 0.0,
        .y = 0.0,
        .width = static_cast<float>(fireball.texture.width),
        .height = static_cast<float>(fireball.texture.height)
      },
      fireball.dest_rect,
      {0,0},
      0,
      RAYWHITE
      );

  // monster draw
  DrawTexturePro(
       monster.texture,
      (Rectangle)
      {
        .x = 0.0,
        .y = 0.0,
        .width = static_cast<float>(monster.texture.width),
        .height = static_cast<float>(monster.texture.height)
      },
      monster.dest_rect,
      {0,0},
      0,
      RAYWHITE
      );

  

  ClearBackground(SKYBLUE);
  
  EndDrawing();
}

UnloadTexture(wizard_tex);

CloseWindow();

}
