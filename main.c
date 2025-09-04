#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

const char *dvd_logo[100] = {
    " ", "⢘", "⣛", "⠟", "⠿", "⢿", "⣿", "⣿", "⣿", "⡆", " ", "⢠", "⣾", "⡿", "⣛",
    "⡟", "⠻", "⢿", "⣶", "⣄", " ", "⣿", "⣿", " ", " ", "⣸", "⣿", "⠇", "⢿", "⣿",
    "⣰", "⣿", "⠋", "⣸", "⣿", "⠃", " ", "⢀", "⣿", "⡿", "⠰", "⠿", "⠷", "⠶", "⠿",
    "⠛", "⠉", " ", "⠘", "⣿", "⡟", "⠁", " ", "⠿", "⠿", "⠾", "⠾", "⠟", "⠋", " ",
    " ", "⣀", "⣀", "⣄", "⣤", "⣤", "⣤", "⣤", "⣤", "⣭", "⣤", "⣤", "⣤", "⣤", "⣤",
    "⣠", "⣀", "⡀", " ", " ", "⠛", "⠻", "⠿", "⠿", "⡿", "⣿", "⣿", "⣥", "⣤", "⣤",
    "⣤", "⣿", "⣿", "⡿", "⡿", "⠿", "⠿", "⠟", "⠋", " "};
const int logo_height = 5, logo_width = 20;

void print_frame(int frame_width, int frame_height) {
    for (int i = 0; i <= frame_width; i++) {
        printf("\033[%d;%dH", 0, i);
        printf("─");
        printf("\033[%d;%dH", frame_height, i);
        printf("─");
    }
    for (int i = 0; i <= frame_height; i++) {
        printf("\033[%d;%dH", i, 0);
        printf("│");
        printf("\033[%d;%dH", i, frame_width);
        printf("│");
    }
    printf("\033[%d;%dH", 0, 0);
    printf("┌");
    printf("\033[%d;%dH", 0, frame_width);
    printf("┐");
    printf("\033[%d;%dH", frame_height, 0);
    printf("└");
    printf("\033[%d;%dH", frame_height, frame_width);
    printf("┘");
}

volatile bool should_quit = false;
void sigint_handler(int) { should_quit = true; }

volatile bool should_print_frame = true;
void sigwinch_handler(int) { should_print_frame = true; }

int main() {
    struct sigaction sigint;
    sigemptyset(&sigint.sa_mask);
    sigint.sa_flags = 0;
    sigint.sa_handler = sigint_handler;
    if (sigaction(SIGINT, &sigint, NULL) == -1) {
        perror("SIGACTION(SIGWINCH)");
        exit(1);
    }

    struct sigaction sigwinch;
    sigemptyset(&sigwinch.sa_mask);
    sigwinch.sa_flags = 0;
    sigwinch.sa_handler = sigwinch_handler;
    if (sigaction(SIGWINCH, &sigwinch, NULL) == -1) {
        perror("SIGACTION(SIGWINCH)");
        exit(1);
    }

    int frame_width = -1, frame_height = -1;

    int x = 2, y = 2;
    int prev_x = 2, prev_y = 2;
    int dx = 1, dy = 3;

    int hits = 0;

    // hide cursor and clear the terminal
    printf("\033[?25l");
    printf("\033[2J");
    fflush(stdout);

    while (!should_quit) {
        if (should_print_frame) {
            printf("\033[2J");
            // get terminal size
            struct winsize terminal_window;
            ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal_window);
            frame_width = terminal_window.ws_col;
            frame_height = terminal_window.ws_row;

            // ensure the logo does not hit between frames
            frame_width = frame_width - (frame_width + logo_width) % abs(dy);
            frame_height = frame_height - (frame_height + logo_height) % abs(dx);

            print_frame(frame_width, frame_height);

            should_print_frame = false;
        }

        // clear the logo at previous position
        for (int i = 0; i < logo_height; i++) {
            printf("\033[%d;%dH", prev_x + i, prev_y);
            for (int j = 0; j < logo_width; j++) {
                printf(" ");
            }
            fflush(stdout);
        }

        // color the logo and print the logo at current position
        printf("\033[%dm", 91 + hits % 7);
        for (int i = 0; i < logo_height; i++) {
            printf("\033[%d;%dH", x + i, y);
            for (int j = 0; j < logo_width; j++) {
                printf("%s", dvd_logo[i * logo_width + j]);
            }
        }
        printf("\033[0m");
        fflush(stdout);

        int next_x = x + dx, next_y = y + dy;
        if (!(1 < (next_x + 0) && (next_x + logo_height - 1) < frame_height)) {
            dx *= -1;
            hits++;
        }
        if (!(1 < (next_y + 0) && (next_y + logo_width - 1) < frame_width)) {
            dy *= -1;
            hits++;
        }

        prev_x = x;
        prev_y = y;

        x += dx;
        y += dy;

        usleep(200 * 1000);
    }

    // show cursor and clear the terminal
    printf("\033[?25h");
    printf("\033[2J");
    fflush(stdout);
    return 0;
}