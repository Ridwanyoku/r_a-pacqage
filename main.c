  #include <ncurses.h>
  #include <stdlib.h> 
  #include <time.h>

  int main(int argc, char *argv[]) 
  {
    // inisiasi variabel
    WINDOW *gameWindow;
    int maxY, maxX;
    int areaMaxY, areaMaxX;

    int plY, plX;

    int bulletStatus = 0, bulletY, bulletX;

    int eneHP = 5, eneStatus = 1, eneX = 2, eneY = 12;
    
    int bossY, bossX;
    int histX[10], histY[10];
    int nextY = 48, nextX = 32;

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
      // kontrol bullet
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
        }

        if (eneHP == 0){
          eneStatus = 0;
        }
      }
      

      // =============
      // enemy movement
      if (eneX + 6 < areaMaxX){
        if (eneStatus) {
          eneX++;
        }
      }


      // if (plX == buahX && plY == buahY) {
        //   histX[numTail] = buahX;
        //   histY[numTail] = buahY;
        //   numTail++;
        //   buahX = (int)(rand() % areaMaxX);
        //   buahY = (int)(rand() % areaMaxY);
        // }
        //=====================================================
        
        //=====================================================
      
        // Gambar player
        mvwprintw(gameWindow, plY, plX, "%s", "I[o]I");
        
        // print bullet
        if (bulletStatus) {
          mvwprintw(gameWindow, bulletY, bulletX, "%s", "@");
        }
        
        // gambar enemy
        if (eneStatus) {
          mvwprintw(gameWindow, eneY, eneX, "%s", "(v:v)");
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