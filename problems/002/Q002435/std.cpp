#include <bits/stdc++.h>
using namespace std;
int len[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> len[i];
    long long screen = 0;
    while (q--)
    {
        int x, y, k;
        cin >> x >> y >> k;
        if (y)
            len[y] = 0;
        int t = x ? len[x] : k;
        if (y)
            len[y] = t;
        else
            screen += t;
    }
    cout << screen << '\n';
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << ' ';
        cout << len[i];
    }
}
