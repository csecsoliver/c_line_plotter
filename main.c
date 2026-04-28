#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEIGHT 30
#define WIDTH 100

// make a multi platform sleep and clear command
#ifdef _WIN32
#include <windows.h>
#define SLEEP(t) Sleep(t * 1000)
#define CLEAR_SCREEN() system("cls")
#else
#include <unistd.h>
#define SLEEP(t) sleep(t)
#define CLEAR_SCREEN() system("clear")
#endif

int64_t make_screen_array(char* screen_buffer);
int64_t draw_symbol(int64_t ball_x, int64_t ball_y, char* screen_buffer , char symbol);
double ask_for_data(char* question);
int64_t* calc_minmax_y(double power,  double slope, double y_intercept, double b);
int64_t draw_max_min_scale(int64_t min, int64_t max, char *screen_buffer);
int64_t draw_graph(double power, double slope, double y_intercept, double b);

int main() {
    printf("a(x-b)^c+d\n");
    double slope = ask_for_data("a");
    double b = ask_for_data("b");
    double power = ask_for_data("c");
    double y_intercept = ask_for_data("d");


   // set up terminal
   printf("\x1b[8;%d;%dt", HEIGHT + 1, WIDTH + 2); // Set terminal size
   printf("\x1b[?25l");                            // make cursor invisible
   CLEAR_SCREEN(); // we will create this in a minute

   // char *screen_buffer = malloc((WIDTH + 1) * HEIGHT + 1);
   // make_screen_array(screen_buffer);
   // draw_symbol(10, 10, screen_buffer, 'o');
   //
   draw_graph(power, slope, y_intercept, b);

   SLEEP(5); // so prompt doesn't show
   CLEAR_SCREEN();
   return 0;
}


int64_t make_screen_array(char* screen_buffer) {
    screen_buffer[0] = '\0';
    for (int64_t y =0; y<HEIGHT; y++) {
        for (int64_t x = 0; x < WIDTH; x++) {
            strcat(screen_buffer, " ");
        }
        if (y < HEIGHT-1) {
            strcat(screen_buffer, "\n");
        }
    }
    return 0;
}

int64_t draw_symbol(int64_t ball_x, int64_t ball_y, char* screen_buffer , char symbol) {
    if (ball_x < 0 || ball_x >=WIDTH || ball_y<0 || ball_y>=HEIGHT) {
        return 1;
    }
    ball_y = -(ball_y - (HEIGHT - 1));
    int64_t location = ball_y * (WIDTH+1) + ball_x;

    screen_buffer[location] = symbol;

    printf("\x1b[H");
    printf("%s", screen_buffer);
    fflush(stdout);

    return 0;
}

double ask_for_data(char* question) {
    while (1) {
        char input_buffer[10];
        printf("Enter %s: ", question);
        fflush(stdout);
        fgets(input_buffer, 10, stdin);

        char* temp_pointer = strchr(input_buffer, '\n');
        if (temp_pointer)  *temp_pointer = '\0';

        double output = strtod(input_buffer, &temp_pointer);

        if (*temp_pointer == '\0') {
            return output;
        } else {
            printf("please enter a number \n");
        }
    }
}

int64_t* calc_minmax_y(double power,  double slope, double y_intercept, double b) {
    int64_t* arr = malloc(2 * sizeof(int64_t));

    arr[0] = INT64_MAX;
    arr[1] = INT64_MIN;

    for (int64_t i = 0; i<WIDTH; i++) {
        int64_t asd = pow(i-b, power)*slope+y_intercept;
        if (asd > arr[1]) {
            arr[1] = asd;
        }
        if (asd < arr[0]) {
            arr[0] = asd;
        }
    }
    return arr;


}
int64_t draw_graph(double power, double slope, double y_intercept, double b) {
    char *screen_buffer = malloc((WIDTH + 1) * HEIGHT + 1);
    int64_t* minmax = calc_minmax_y(power, slope, y_intercept, b);
    int64_t min_y = minmax[0];
    int64_t max_y = minmax[1];
    make_screen_array(screen_buffer);


    // draw x axis
    int64_t x_axis_location;
    if (min_y == max_y) {
        x_axis_location = (HEIGHT / 2) - y_intercept;
    } else {
        double x_axis_ratio = (0.0 - (min_y)) / (max_y - min_y);
        x_axis_location = (int64_t)((HEIGHT-1) * x_axis_ratio);
    }
    if (x_axis_location < 0) x_axis_location =0;
    if (x_axis_location > HEIGHT-1) x_axis_location = HEIGHT -1;
    for (int64_t i =0; i<WIDTH; i++) {
        char sym = '-';
        if (i%10 == 0) sym = '+';
        draw_symbol(i, x_axis_location, screen_buffer, sym);
    }

    // draw line
    for (int64_t i = 0; i< WIDTH; i++) {
        double y = slope * pow(i-b, power) + y_intercept;
        int64_t normal_y;
        if (min_y == max_y) {
            normal_y = HEIGHT / 2;
        } else {
            normal_y = (int64_t)(  (HEIGHT - 1) * ( (y-min_y) / (max_y - min_y) )  );
        }
        if (normal_y < 0) normal_y = 0;
        if (normal_y > HEIGHT - 1) normal_y = HEIGHT - 1;
        draw_symbol(i, normal_y, screen_buffer, 'o');
    }

    draw_max_min_scale(min_y, max_y, screen_buffer);
    // ((int(*)())((int64_t)&main))();
    free(screen_buffer);
    free(minmax);
    return 0;
}

int64_t draw_max_min_scale(int64_t min, int64_t max, char *screen_buffer) {

  char min_string[20], max_string[20];

  if (min == max) {
    snprintf(max_string, sizeof(max_string), "%lld", (long long)max);

    int64_t location = (HEIGHT / 2) * (WIDTH + 1);
    size_t flat_len = strlen(max_string);
    if (flat_len > WIDTH) {
      flat_len = WIDTH;
    }
    memcpy(&screen_buffer[location], max_string, flat_len);

    printf("\x1b[H");
    printf("%s", screen_buffer);
    fflush(stdout);

    return 0;
  }

  snprintf(min_string, sizeof(min_string), "%lld", (long long)min);
  snprintf(max_string, sizeof(max_string), "%lld", (long long)max);

  size_t max_len = strlen(max_string);
  if (max_len > WIDTH) {
    max_len = WIDTH;
  }
  memcpy(&screen_buffer[0], max_string, max_len);

  int64_t location = (HEIGHT - 1) * (WIDTH + 1);
  size_t min_len = strlen(min_string);
  if (min_len > WIDTH) {
    min_len = WIDTH;
  }
  memcpy(&screen_buffer[location], min_string, min_len);

  printf("\x1b[H");
  printf("%s", screen_buffer);
  fflush(stdout);

  return 0;
}
