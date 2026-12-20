#include<raylib.h>
#include<vector>



const int width = 800;
const int height = 600;

float wiz_x = 50.0;
float fireball_x = (2 * wiz_x) + 15; 
float monster_x = wiz_x * 12.0;

int score = 0;
bool fire = false;
bool mons = true;

bool collision = false;

typedef struct
{

Texture2D texture;
Rectangle dest_rect;
// Vector2D vel;

}sprite;

void move_fireball(sprite* fireball)
{
    // fireball->vel.x = 0.0;
  //  if(IsKeyDown(KEY_F))
   
    //  fireball.vel.x = 50.0;
     fireball_x += 15.0;
     fireball->dest_rect.x += (fireball_x * GetFrameTime());
   
    
 //   fireball->dest_rect.x += (50.0 * GetFrameTime());
}

bool check_collision(sprite* fireball,sprite* monster)
{ 
  if(CheckCollisionRecs(fireball->dest_rect,monster->dest_rect)) score += 50; 
  return true;
}

void draw_fireball(sprite* fireball)
{
  
   DrawTexturePro(
       fireball->texture,
       (Rectangle)
       {
         .x = 0.0,
         .y = 0.0,
         .width = static_cast<float>(fireball->texture.width),
         .height = static_cast<float>(fireball->texture.height)
       },
       fireball->dest_rect,
      {0,0},
       0,
       RAYWHITE
       );

   if(fireball->dest_rect.x >= width)
   { 
     fireball_x = (2 * wiz_x) + 15;
     fireball->dest_rect.x = fireball_x;
     fire = false;

   }
}

void draw_monster(sprite* monster,sprite* fireball)
{

  if( fireball->dest_rect.x >= monster->dest_rect.x)
   { 
    mons = 0;
    return;
  }

 
     DrawTexturePro(
       monster->texture,
      (Rectangle)
      {
        .x = 0.0,
        .y = 0.0,
        .width = static_cast<float>(monster->texture.width),
        .height = static_cast<float>(monster->texture.height)
      },
      monster->dest_rect,
      {0,0},
      0,
      RAYWHITE
      );

}

int main()
{



InitWindow(width,height,"Wizmo");

SetTargetFPS(60);

Texture2D wizard_tex = LoadTexture("res/wizard.png");
Texture2D fireball_tex = LoadTexture("res/fireball.png");
Texture2D monster_tex = LoadTexture("res/monster.png");

sprite wizard = (sprite)
{
  .texture = wizard_tex,
  .dest_rect = (Rectangle)
  {
    .x = wiz_x,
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
    .x = fireball_x,
    .y = 80.0,
    .width = 50.0,
    .height = 100.0
  }
};

// [[maybe_unused]]

sprite monster = (sprite)
{
  .texture = monster_tex,
  .dest_rect = (Rectangle)
  {
    .x = monster_x,
    .y = 80.0,
    .width = 80.0,
    .height = 100.0
  }
};




while(!WindowShouldClose())
{

   // UPDATE SECTION  
      
 // move_fireball(&fireball);
 
   //collision =  check_collision(&fireball,&monster);
  if(IsKeyDown(KEY_F)) fire = true;
  // if(collision) mons = false;


  BeginDrawing();
   

  // draw score

  DrawText(TextFormat("Score : %d",score),50,50,20,RED);
  DrawText(TextFormat("fireball_x : %f",fireball_x),50,300,20,RED);
  DrawText(TextFormat("monster_x : %f",monster_x),50,400,20,RED);
  DrawText(TextFormat("mons : %d",mons),50,500,20,RED);
  DrawText(TextFormat("collision : %d",collision),50,550,20,GREEN);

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

  if(fire)
  {
     draw_fireball(&fireball);
     DrawRectangleLinesEx(fireball.dest_rect,2,BLUE);
     move_fireball(&fireball);
  }

 if(mons)  { 
  draw_monster(&monster,&fireball); 
  DrawRectangleLinesEx(monster.dest_rect,2,RED);
 };
     

// fireball draw 
 /*  DrawTexturePro(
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
*/ 
  // monster draw
  
/*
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
 
 */

  ClearBackground(SKYBLUE);
  
  EndDrawing();
}

UnloadTexture(wizard_tex);
UnloadTexture(fireball_tex);
UnloadTexture(monster_tex);

CloseWindow();

}
