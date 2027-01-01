#include <bits/stdc++.h>
using namespace std;
int main()
{
    int h, m, s, t;
    scanf("%d:%d:%d%d", &h, &m, &s, &t);
    int x = (h * 3600 + m * 60 + s + t) % 86400;
    printf("%02d:%02d:%02d\n", x / 3600, x / 60 % 60, x % 60);
}
