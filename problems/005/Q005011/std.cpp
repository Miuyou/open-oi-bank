#include <bits/stdc++.h>
using namespace std;
int nxt[200010], pos[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        nxt[x] = i;
    }
    int k = 0;
    for (int x = nxt[0]; x; x = nxt[x])
        pos[x] = ++k;
    while (q--)
    {
        int x;
        cin >> x;
        cout << pos[x] << " " << nxt[x] << "\n";
    }
}
