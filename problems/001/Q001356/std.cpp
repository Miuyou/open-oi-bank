#include <bits/stdc++.h>
using namespace std;
vector<int> file[200005];
int need[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        file[i].resize(k);
        for (int &x : file[i])
            cin >> x;
    }
    int cnt = 0;
    bool conflict = false;
    while (q--)
    {
        int x, b;
        cin >> x >> b;
        int t = b ? 1 : -1;
        if (need[x] && need[x] != t)
            conflict = true;
        if (!need[x] && b)
            ++cnt;
        need[x] = t;
    }
    if (conflict)
    {
        cout << "0 0";
        return 0;
    }
    int ans = 0, id = 0;
    for (int i = 1; i <= n; ++i)
    {
        int got = 0;
        bool ok = true;
        for (int x : file[i])
        {
            if (need[x] == 1)
                ++got;
            if (need[x] == -1)
                ok = false;
        }
        if (ok && got == cnt)
        {
            if (!id)
                id = i;
            ++ans;
        }
    }
    cout << ans << ' ' << id;
}
