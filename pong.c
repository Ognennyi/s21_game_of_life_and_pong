#include <stdio.h>
int draw(int az, int km, int bal_y, int bal_x, int count_az, int count_km);

int main() {
    int count_az = 0;
    int count_km = 0;
    char key;
    int az = 11;
    int km = 11;
    int ball_x;
    int ball_y;
    int first_flag = 0;
    int flag_kyda_letit;  // если от az до km, то 1, если от km до az, то 2
    char flag_vverx_vniz;  // если вниз, то -, если вверх +, то минус координат делают
    int flag_stolknovenie = 0;

    // если первый ходит az, то шарик ближе к km
    //  отрисовка поля 1 раз, сразу шарик на поле
    draw(az, km, 11, 39, 0, 0);
    while (count_az != 21 && count_km != 21) {
        scanf("%c", &key);
        if (key == 'a' || key == 'z' || key == 'k' || key == 'm' || key == ' ') {
            // проверяю начальную позицию шарика
            if (first_flag == 0 && (key == 'a' || key == 'z')) {
                first_flag = 1;
                ball_y = 11;
                ball_x = 38;
                flag_kyda_letit = 1;
                flag_vverx_vniz = '-';
            } else if (first_flag == 0 && (key == 'k' || key == 'm')) {
                first_flag = 1;
                ball_y = 11;
                ball_x = 37;
                flag_kyda_letit = 2;
                flag_vverx_vniz = '+';
            } else if (first_flag == 0 && key == ' ') {
                first_flag = 1;
                ball_y = 11;
                ball_x = 37;
                flag_kyda_letit = 1;
                flag_vverx_vniz = '-';
            }

            // смотрим какая клавиша нажата
            if (key == 'a' && az + 2 < 24) {
                az += 1;
            }
            if (key == 'z' && az - 2 > 0) {
                az -= 1;
            }
            if (key == 'k' && km + 2 < 24) {
                km += 1;
            }
            if (key == 'm' && km - 2 > 0) {
                km -= 1;
            }

            // столкновение с платформочкой az
            if ((az == ball_y || az + 1 == ball_y || az - 1 == ball_y) && ball_x == 2) {
                flag_stolknovenie = 1;
                flag_kyda_letit = 1;
                if (flag_vverx_vniz == '+') {
                    ball_y -= 1;
                    ball_x += 1;
                } else if (flag_vverx_vniz == '-') {
                    ball_y += 1;
                    ball_x += 1;
                }
            }
            // столкновение с платформочкой km
            if ((km == ball_y || km + 1 == ball_y || km - 1 == ball_y) && ball_x == 77) {
                flag_stolknovenie = 1;
                flag_kyda_letit = 2;
                if (flag_vverx_vniz == '+') {
                    ball_y -= 1;
                    ball_x -= 1;
                } else if (flag_vverx_vniz == '-') {
                    ball_y += 1;
                    ball_x -= 1;
                }
            }

            // столкновение с краем от az к km
            if (flag_kyda_letit == 1) {
                if (ball_y == 1) {
                    flag_stolknovenie = 1;
                    ball_x++;
                    ball_y++;
                    flag_vverx_vniz = '-';
                } else if (ball_y == 23) {
                    flag_stolknovenie = 1;
                    ball_x++;
                    ball_y--;
                    flag_vverx_vniz = '+';
                }
            }
            // столкновение с краем от km к az
            if (flag_kyda_letit == 2) {
                if (ball_y == 1) {
                    flag_stolknovenie = 1;
                    ball_x--;
                    ball_y++;
                    flag_vverx_vniz = '-';
                } else if (ball_y == 23) {
                    flag_stolknovenie = 1;
                    ball_x--;
                    ball_y--;
                    flag_vverx_vniz = '+';
                }
            }

            // столкновение с "воротами"
            if (ball_x == 1) {
                flag_stolknovenie = 1;

                ball_y = 11;
                ball_x = 38;
                flag_kyda_letit = 1;
                flag_vverx_vniz = '-';
                count_km++;

            } else if (ball_x == 78) {
                flag_stolknovenie = 1;
                ball_y = 11;
                ball_x = 37;
                flag_kyda_letit = 2;
                flag_vverx_vniz = '+';
                count_az++;
            }

            // если никакого столкновения не произошло и шарик просто летит
            if (flag_stolknovenie == 0) {
                if (flag_kyda_letit == 1) {
                    if (flag_vverx_vniz == '+') {
                        ball_x++;
                        ball_y--;
                    } else {
                        ball_y++;
                        ball_x++;
                    }
                } else {
                    if (flag_vverx_vniz == '+') {
                        ball_x--;
                        ball_y--;
                    } else {
                        ball_x--;
                        ball_y++;
                    }
                }
            }

            flag_stolknovenie = 0;
            // вызываем функцию отрисовки
            draw(az, km, ball_y, ball_x, count_az, count_km);
        }
    }
    if (count_az == 21) {
        printf("Победил первый игрок(az)");
    } else if (count_km == 21) {
        printf("Победил второй игрок(km)");
    }
    return 0;
}

int draw(int az, int km, int bal_y, int bal_x, int count_az, int count_km) {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            // рисуем низ и верх
            if (i == 0) {
                //  отрисовка счёта игрока az
                if (j == 26) {
                    printf("%d", count_az);
                } else if (j == 52) {  //  отрисовка счёта игрока km
                    printf("%d", count_km);
                } else {
                    printf("_");
                }
            } else if (i == 24) {
                printf("_");
            } else {
                // рисуем боковинки
                if (((i == az || i == az - 1 || i == az + 1) && j == 1) ||
                    ((i == km || i == km - 1 || i == km + 1) && j == 78) || (i == bal_y && j == bal_x)) {
                    printf("*");

                } else {
                    // смотрим где у нас лпатформочки и шарик
                    if (j == 0 || j == 79 || (j == 39 && i != 1)) {
                        printf("|");
                    }
                    // если мы не там, где нужно, то ставим пробельчик

                    else
                        printf(" ");
                }
            }
        }
        printf("\n");
    }

    return 0;
}
