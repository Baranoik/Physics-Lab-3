#include "console_body.h"
#include "physics.h"
#include <iostream>
#include <iomanip>
#include <chrono>

//=================================================
// Выводим положение до и после удара.

void show_result(int mode){
  Scene scene;
  std::cout << "Frame    x         speed     hits\n";

  for(int i = 0; i <= 10; i++){
    Body body = scene.fast[0];
    std::cout << i << "        " << body.x << "    "
              << body.speed << "    " << scene.hits << "\n";
    scene.next_frame(mode);
  }
}

//=================================================
// Замеряем только расчёт. Вывод в консоль в замер не входит.

void check_time(int mode){
  double total_ms = 0;
  for(int i = 0; i < 10000; i++){
    Scene scene;
    auto start = std::chrono::steady_clock::now();

    for(int frame = 0; frame < 30; frame++){
      scene.next_frame(mode);
    }

    auto end = std::chrono::steady_clock::now();
    total_ms += std::chrono::duration<double, std::milli>(end - start).count();
  }
  std::cout << mode << " : " << total_ms / 300000 << " ms/frame\n";
}

//=================================================

void State::start_skrin(){
  char choice;
  std::cout << std::fixed << std::setprecision(8);
  std::cout << "1 - Discrete\n2 - CCD\n3 - Multi-rate\n4 - All 240 Hz\n"
            << "5 - Test time\nx - Exit\n";

  while(std::cin >> choice && choice != 'x'){
    if(choice >= '1' && choice <= '4'){
      show_result(choice - '0');
    }
    if(choice == '5'){
      for(int mode = 1; mode <= 4; mode++){
        check_time(mode);
      }
    }
  }
}
