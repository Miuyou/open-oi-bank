#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int color[N];
int main()
{
    int n, q;
    cin >> n >> q;
    int tot = 0;
    for (int p = 2; p <= n; ++p)
    {
        if (color[p])
            continue;
        ++tot;
        for (int x = p; x <= n; x += p)
            if (!color[x])
                color[x] = tot;
    }
    cout << tot << '\n';
    while (q--)
    {
        int x;
        scanf("%d", &x);
        printf("%d\n", color[x]);
    }
}
