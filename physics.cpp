#include "physics.h"

//=================================================
// Начальная расстановка. x и y — левый верхний угол.

Scene::Scene(){
  walls.push_back({300, 28, 0, 10});
  walls.push_back({300, 92, 0, 10});
  walls.push_back({300, 156, 0, 10});

  fast.push_back({80, 30, SPEED, 4});

  for(int i = 0; i < 10; i++){
    slow.push_back({40.0 + 15*i, 52.0 + 9*i, 80.0 + 20*i, 5});
  }

  for(int i = 0; i < 5; i++){
    stack.push_back({302, 145.0 - 5*i, 0, 5});
  }
}

//=================================================
// На каждой дорожке только одна стенка. После удара путь назад свободен.

void Scene::move_body(Body& body, double time, bool use_ccd){
  double next_x = body.x + body.speed * time;

  for(auto wall : walls){
    if(body.y >= wall.y + wall.size || body.y + body.size <= wall.y){
      continue;
    }

    // В обычном режиме смотрим, где окажется квадрат в конце шага.
    // Если он уже за стеной, то пропускаем удар. CCD эту проверку пропускает.
    if(!use_ccd && next_x > wall.x + wall.size){
      continue;
    }

    double contact_x = wall.x - body.size;
    if(body.speed > 0 && body.x <= contact_x && next_x >= contact_x){
      double time_to_hit = (contact_x - body.x) / body.speed;
      double time_left = time - time_to_hit;

      body.speed = -body.speed * BOUNCE;
      body.x = contact_x + body.speed * time_left;
      hits++;
      return;
    }
  }

  body.x = next_x;
}

//=================================================
// Стопка падает вниз. Сначала считаем нижний блок, потом остальные.

void Scene::move_stack(double time){
  double floor_y = walls.back().y;
  for(auto& block : stack){
    block.speed += GRAVITY * time;
    block.y += block.speed * time;

    if(block.y >= floor_y - block.size){
      block.y = floor_y - block.size;
      block.speed = 0;
    }
    floor_y = block.y;
  }
}

//=================================================
// Один кадр всегда занимает 1/60 секунды.

void Scene::next_frame(int mode){
  int slow_rate = RATE;
  if(mode == ALL_FAST){
    slow_rate = FAST_RATE;
  }

  int fast_rate = slow_rate;
  if(mode == MULTI_RATE){
    fast_rate = FAST_RATE;
  }

  for(int i = 0; i < slow_rate / FRAME_RATE; i++){
    for(auto& body : slow){
      move_body(body, 1.0 / slow_rate, mode == CCD);
    }
    move_stack(1.0 / slow_rate);
  }

  // Группы не сталкиваются друг с другом, поэтому их можно считать отдельно.
  for(int i = 0; i < fast_rate / FRAME_RATE; i++){
    for(auto& body : fast){
      move_body(body, 1.0 / fast_rate, mode == CCD);
    }
  }
}

