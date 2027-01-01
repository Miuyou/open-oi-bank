#include <bits/stdc++.h>
using namespace std;
const int P = 1000000007, N = 1000010;
int area[N], edge[N];
int main()
{
    int q, h = 0;
    long long side = 1, inner = 0;
    area[0] = 1;
    edge[0] = 4;
    cin >> q;
    while (q--)
    {
        int t;
        scanf("%d", &t);
        while (h < t)
        {
            ++h;
            area[h] = 8LL * area[h - 1] % P;
            inner = (8 * inner + 4 * side) % P;
            side = 3 * side % P;
            edge[h] = (inner + 4 * side) % P;
        }
        printf("%d %d\n", area[t], edge[t]);
    }
}
