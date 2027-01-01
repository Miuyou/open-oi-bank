#include <bits/stdc++.h>
using namespace std;
int p[1000010];
int main()
{
    int n;
    cin >> n;
    int r = n;
    while (r >= 0)
    {
        int u = 1;
        while (u <= r)
            u *= 2;
        u--;
        int l = u - r;
        for (int i = l; i <= r; ++i)
            p[i] = u - i;
        r = l - 1;
    }
    cout << 1LL * n * (n + 1) << "\n";
    for (int i = 0; i <= n; ++i)
        printf("%d%c", p[i], i == n ? '\n' : ' ');
}
