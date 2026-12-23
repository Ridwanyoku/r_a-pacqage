  #include <ncurses.h>
  #include <stdlib.h> 
  #include <time.h>

  int main(int argc, char *argv[]) 
  {
    // inisiasi variabel
    WINDOW *gameWindow;
    int maxY, maxX;
    int areaMaxY, areaMaxX;
    int direction = 1;

    // inisiasi player
    int plStatus = 1, plY, plX;
    int bulletStatus = 0, bulletY, bulletX;

    // inisiasi enemy
    int eneStep = 0, eneHP = 5, eneStatus = 1, eneX = 6, eneY = 12;
    int eneBulletStatus = 0, eneBulletX, eneBulletY;

  // int eneStatus[NUM_ENEMIES] = {1, 1, 1, 1};
  // int eneHP[NUM_ENEMIES]     = {5, 5, 5, 5};
  // int eneX[NUM_ENEMIES]      = {5, 19, 33, 47};
  // int eneY[NUM_ENEMIES]      = {10, 10, 10, 10};
  // int eneStep[NUM_ENEMIES]   = {0, 0, 0, 0};
  // int eneDir[NUM_ENEMIES]    = {1, 1, 1, 1};
    
    int bossY, bossX;
    int histX[10], histY[10];
    int nextY =24, nextX = 30;

    // inisiasi variabel dan game logic
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    srand(time(NULL));

    if (has_colors() == FALSE) {
          endwin();
          printf("Your terminal does not support color\n");
          exit(1);
      }
    
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    
    getmaxyx(stdscr, maxY, maxX);
    
    gameWindow = newwin(32, 64, 4, 24);
    getmaxyx(gameWindow, areaMaxY, areaMaxX);
    box(gameWindow, 0, 0);
    
    // gameloop
    while (1) {
      werase(gameWindow);
      // Handle Control
      int ch = getch();
      //=====================================================
      // Handle semua key
      if (ch == 'q' || ch == 'Q') {
        break;
      }
      if (ch == KEY_UP || ch == 'W' || ch == 'w') {
        nextY = plY - 1;
        nextX = plX;
      }
      if (ch == KEY_DOWN || ch == 'S' || ch == 's') {
        nextY = plY + 1;
        nextX = plX;
      }
      if (ch == KEY_LEFT || ch == 'A' || ch == 'a') {
        nextY = plY;
        nextX = plX - 1;
      }
      if (ch == KEY_RIGHT || ch == 'D' || ch == 'd') {
        nextY = plY;
        nextX = plX + 1;
      }
      
      //=====================================================
      // kontrol batas player
      if (nextX < 3) nextX = 1;
      if (nextX >= areaMaxX-1) nextX = areaMaxX-2;
      if (nextY < 1) nextY = 1;
      if (nextY >= areaMaxY-1) nextY = areaMaxY-2;
      plX = nextX;
      plY = nextY;

      //=====================================================
      // kontrol player bullet
      if ((ch == 'J' || ch == 'j') && !bulletStatus) {
        bulletY = plY - 1, bulletX = plX + 2;
        bulletStatus = 1;
      }
      
      if (bulletStatus) {
        bulletY--;
        if (bulletY < 0) {
          bulletStatus = 0;
        }
      }
      
      //=====================================================
      // kontrol hit
      if (bulletStatus && eneStatus) {
        if (bulletY == eneY && (bulletX >= eneX && bulletX <= eneX + 4)) {
          eneHP--;
          bulletStatus = 0;
          napms(100);
        }

        if (eneHP == 0){
          eneStatus = 0;
        }
      }
      
      if (eneBulletStatus && plStatus) {
        if (eneBulletY == plY && (eneBulletX >= plX && eneBulletX <= plX + 4)) {
          plStatus = 0;
          bulletStatus = 0;
        }
      }

      

      // =============
      // enemy movement
      if (eneStep == 48) {
        eneStep = 0;
        direction = direction * -1;
      }

      if (eneStatus) {
          eneStep++;
          eneX = eneX + direction;
      }

      if (!eneBulletStatus) {
        eneBulletY = eneY + 1, eneBulletX = eneX + 2;
        eneBulletStatus = 1;
      }
      
      if (eneBulletStatus) {
        eneBulletY++;
        if (eneBulletY > areaMaxY) {
          eneBulletStatus = 0;
        }
      }



      // =======================================================
        // Gambar player
        if (plStatus) {
          mvwprintw(gameWindow, plY, plX, "%s", "I[o]I");
        } else {
          mvwprintw(gameWindow, 16, 28, "%s", "GAME OVER");
          box(gameWindow, 0, 0);
          wrefresh(gameWindow);
          napms(2000);
          break;
        }
        
        
        // gambar enemy
        if (eneStatus) {
          mvwprintw(gameWindow, eneY, eneX, "%s", "(v:v)");
        } else {
          mvwprintw(gameWindow, 16, 30, "%s", "YOU WIN");
          box(gameWindow, 0, 0);
          wrefresh(gameWindow);
          napms(2000);
          break;
        }
        
        // print bullet
        if (bulletStatus) {
          mvwprintw(gameWindow, bulletY, bulletX, "%s", "@");
        }
        
        if (eneBulletStatus) {
          mvwprintw(gameWindow, eneBulletY, eneBulletX, "%s", "$");
        }

        // gambar area
        box(gameWindow, 0, 0);
        // gambar boss
        // mvwprintw(gameWindow, eneY = 5, bossX = 31, "%s", "!=[<>]=!");
        // mvwprintw(gameWindow, eneY = 6, bossX = 32, "%s", "|{[]}|");

      // Refresh untuk menampilkan
      wrefresh(gameWindow);
      //=====================================================

      napms(100); 
    }

    delwin(gameWindow);
    curs_set(1);
    endwin();
     
    return 0;
  }