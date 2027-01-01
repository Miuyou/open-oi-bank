#include <bits/stdc++.h>
using namespace std;
const int N = 4000 + 10;
const int M = (N + 63) / 64;
unsigned long long out[N][M], in[N][M];
char a[N];
void change(int x, int y)
{
    out[x][y / 64] ^= 1ULL << (y % 64);
    in[y][x / 64] ^= 1ULL << (x % 64);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        scanf("%s", a);
        for (int j = 0; j < n; ++j)
        {
            if (a[j] == '1')
                change(i, j);
        }
    }
    while (q--)
    {
        char c;
        int x, y;
        scanf(" %c%d%d", &c, &x, &y);
        --x;
        --y;
        if (c == 'C')
        {
            change(x, y);
            continue;
        }
        int l = 0, r = 0, same = 0;
        for (int i = 0; i * 64 < n; ++i)
        {
            unsigned long long u = out[x][i] & in[y][i];
            unsigned long long v = out[y][i] & in[x][i];
            l += __builtin_popcountll(u);
            r += __builtin_popcountll(v);
            same += __builtin_popcountll(u & v);
        }
        printf("%d\n", l * r - same);
    }
}
