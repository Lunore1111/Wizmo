#include<raylib.h>
#include<vector>
using namespace std;

typedef enum 
{
start_page,
play_page
  // over_page
}game_state;

const int width = 800;
const int height = 600;

float wiz_x = 50.0;
float wiz_y = 80.0;

float fireball_x = (2 * wiz_x) + 15; 
float monster_x = wiz_x * 12.0;

float fireball_y = (wiz_y - 20.0);

int score = 0;
bool fire = false;
bool mons = true;

int mons_destroy_pos = 0;

bool collision = false;

float blast_display_time = 0.0f;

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
     fireball_x += 30.0;
     fireball->dest_rect.x += (fireball_x * GetFrameTime());
   
    
 //   fireball->dest_rect.x += (50.0 * GetFrameTime());
}

void apply_gravity(sprite* wizard)
{
   wiz_y += 50.0;
   wizard->dest_rect.y += (wiz_y * GetFrameTime());
}

void move_up(sprite* wizard)
{
  if(IsKeyDown(KEY_W))
  {
  //   DrawText("the move_up part run",100,100,20,BLUE);

    wizard->dest_rect.y += (-120.0 * GetFrameTime());
    wiz_y = wizard->dest_rect.y;
    fireball_y = (wiz_y - 20.0);
  }
}

void move_down(sprite* wizard)
{
  if(IsKeyDown(KEY_S))
  {
    wizard->dest_rect.y += (120.0* GetFrameTime());
    wiz_y = wizard->dest_rect.y;
    fireball_y = (wiz_y - 20.0);
  }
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

void draw_blast(sprite* blast,float alpha)
{

 DrawTexturePro(
      blast->texture,
      (Rectangle)
      {
        .x = 0.0,
        .y = 0.0,
        .width = static_cast<float>(blast->texture.width),
        .height = static_cast<float>(blast->texture.height)
      },
      blast->dest_rect,
      {0,0},
      0,
      Fade(RED,alpha)
    );

}


vector<sprite> monsters;
vector<float> monster_ys = {100.0,200.0,300.0};

void create_monsters(Texture2D* monster)
{
    sprite demo_monster = (sprite)
   {
     .texture = *monster,
     .dest_rect = (Rectangle)
      {
        .x = monster_x,
        .y = 0.0,
        .width = 80.0,
        .height = 100.0
      }
   };
  for(int i=0;i<monster_ys.size();i++)
  {
      demo_monster.dest_rect.y = monster_ys[i];
      monsters.push_back(demo_monster);
  }
}

void draw_monster(sprite* fireball,sprite* blast)
{

  for(int i=0;i<monsters.size();i++)
  {
    
  if(CheckCollisionRecs(monsters[i].dest_rect,fireball->dest_rect))
   {
    blast->dest_rect.y = monsters[i].dest_rect.y;
    blast_display_time = 1.5f;
    score += 50;
    monsters.erase(monsters.begin() + i);
    return;
  }
  if(monsters.size() <= 0) mons = false;

   DrawTexturePro(
       monsters[i].texture,
      (Rectangle)
      {
        .x = 0.0,
        .y = 0.0,
        .width = static_cast<float>(monsters[i].texture.width),
        .height = static_cast<float>(monsters[i].texture.height)
      },
      monsters[i].dest_rect,
      {0,0},
      0,
      RAYWHITE
      );
    DrawRectangleLinesEx(monsters[i].dest_rect,2,RED);
   }
}

int main()
{

 //  SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_RESIZABLE);

InitWindow(width,height,"Wizmo");
 
SetTargetFPS(60);

Texture2D start_page_bg= LoadTexture("res/start_page.png");
Texture2D background = LoadTexture("res/wizmo_bg.png");

Texture2D wizard_tex = LoadTexture("res/wizard.png");
Texture2D fireball_tex = LoadTexture("res/fireball.png");
Texture2D monster_tex = LoadTexture("res/monster.png");
Texture2D blast_tex = LoadTexture("res/blast.png");

// start_page_bg

Rectangle start_page_bg_src = (Rectangle)
{
  .x = 0.0,
  .y = 0.0,
  .width = static_cast<float>(start_page_bg.width),
  .height = static_cast<float>(start_page_bg.height)
};

Rectangle start_page_bg_dest_rect = (Rectangle)
{
  .x = 0.0,
  .y = 0.0,
  .width  = static_cast<float>(width),
  .height = static_cast<float>(height)
};



//background rects 
Rectangle bg_src = (Rectangle)
{
  .x = 0.0,
  .y = 0.0,
  .width = static_cast<float>(background.width),
  .height = static_cast<float>(background.height)
};

Rectangle bg_dest_rect = (Rectangle)
{
  .x = 0.0,
  .y = 0.0,
  .width  = static_cast<float>(width),
  .height = static_cast<float>(height)
};


// game assets struct 

sprite wizard = (sprite)
{
  .texture = wizard_tex,
  .dest_rect = (Rectangle)
  {
    .x = wiz_x,
    .y = wiz_y,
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
    .y = fireball_y,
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

sprite blast = (sprite)
{
  .texture = blast_tex,
  .dest_rect = (Rectangle)
  {
    .x = monster_x,
    .y = 80.0,
    .width = 100.0,
    .height = 80.0
  }
};


create_monsters(&monster_tex);

game_state gs = start_page;

Rectangle start_button = (Rectangle) {270.0,390.0,100.0,100.0};;

while(!WindowShouldClose())
{
 
        if(CheckCollisionPointRec(GetMousePosition(),start_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
          gs = play_page;
        }

  switch(gs)
   {
    case start_page:
        BeginDrawing(); 
        ClearBackground(RAYWHITE);
        DrawTexturePro(
            start_page_bg,
            start_page_bg_src,
            start_page_bg_dest_rect,
            {0,0},
            0,
            RAYWHITE);
        DrawRectangleRec(start_button,Fade(BLACK,0.05));
        DrawText("Start",270,390,20,RED);
        EndDrawing();
        break;
  
    
    case play_page:

    // UPDATE SECTION  
    
    ClearBackground(RAYWHITE);
    DrawTexturePro(background,bg_src,bg_dest_rect,{0,0},0,RAYWHITE);

  move_up(&wizard);
  move_down(&wizard);
  fireball.dest_rect.y = fireball_y;

  if(wizard.dest_rect.y > static_cast<float>(height) - wizard.dest_rect.height)
  { 
    wizard.dest_rect.y = static_cast<float>(height) - wizard.dest_rect.height; 
  }

  if(IsKeyDown(KEY_F)) fire = true;
  // if(collision) mons = false;

  if(blast_display_time > 0.0f) blast_display_time -= GetFrameTime();

  BeginDrawing();
   

  // draw score

  DrawText(TextFormat("Score : %d",score),50,80,20,RED);
  // DrawText(TextFormat("wiz_y  : %f,wiz.dest_rect.y : %f",wiz_y,wizard.dest_rect.y),50,300,20,RED);
  // DrawText(TextFormat("fireball.dest_rect.y : %f",fireball.dest_rect.y),50,350,20,BLACK); 

  //DrawText(TextFormat("firball_x : %f",fireball_x),50,300,20,RED);
  
   DrawText(TextFormat("monsters_size : %d",monsters.size()),50,400,20,RED);
  // DrawText(TextFormat("mons : %d",mons),50,500,20,RED);
  // DrawText(TextFormat("collision : %d",collision),50,550,20,GREEN);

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
     // DrawRectangleLinesEx(fireball.dest_rect,2,BLUE);
     move_fireball(&fireball);
  }

 if(mons)  { 
  draw_monster(&fireball,&blast); 
  // DrawRectangleLinesEx(monster.dest_rect,2,RED);
 };
 
 if(blast_display_time > 0.0f)
 { 
   float alpha = blast_display_time / 1.5f;
   draw_blast(&blast,alpha);
 }

  EndDrawing();
  break;
   
   } // switch 
   
} // while 

UnloadTexture(start_page_bg);
UnloadTexture(background);
UnloadTexture(wizard_tex);
UnloadTexture(fireball_tex);
UnloadTexture(monster_tex);
UnloadTexture(blast_tex);

CloseWindow();

}
