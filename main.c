#include <ncurses.h>
#include <stdlib.h> 
#include <time.h>

int main(int argc, char *argv[]) 
{
  // inisiasi variabel
  WINDOW *gameWindow;
  int maxY, maxX;
  int areaMaxY, areaMaxX;

  int bossY, bossX;
  int plY, plX;
  int eneX = 12, eneY = 32;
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

  // kontrol player
  while (1) {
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
    if (ch == 'z' || 'j') {
      mvwprintw(gameWindow, plY - 2, plX + 1, "%s", "@");
    }
    //=====================================================

    //=====================================================
    if (nextX < 3) nextX = 1;
    if (nextX >= areaMaxX-1) nextX = areaMaxX-2;
    if (nextY < 1) nextY = 1;
    if (nextY >= areaMaxY-1) nextY = areaMaxY-2;
    plX = nextX;
    plY = nextY;
    //=====================================================

    //=====================================================
    // terkena peluru?
    // if (plX == buahX && plY == buahY) {
    //   histX[numTail] = buahX;
    //   histY[numTail] = buahY;
    //   numTail++;
    //   buahX = (int)(rand() % areaMaxX);
    //   buahY = (int)(rand() % areaMaxY);
    // }
    //=====================================================
    // Hapus gambar sebelumnya
    werase(gameWindow);
    box(gameWindow, 0, 0);
    //=====================================================
    
    //=====================================================
    // Gambar player
    mvwprintw(gameWindow, plY, plX, "%s", "I[o]I");


    // gambar enemy
    mvwprintw(gameWindow, eneY = 12, eneX = 32, "%s", "(v:v)");
    
    // gambar boss
    // mvwprintw(gameWindow, eneY = 5, bossX = 31, "%s", "!=[<>]=!");
    // mvwprintw(gameWindow, eneY = 6, bossX = 32, "%s", "|{[]}|");

    // Refresh untuk menampilkan
    wrefresh(gameWindow);
    //=====================================================

    // napms(100); 
  }

  delwin(gameWindow);
  curs_set(1);
  endwin();
  
  return 0;
}