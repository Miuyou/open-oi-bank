#include <bits/stdc++.h>
using namespace std;
int kind[200005], value[200005], last[4], target[4], cnt[16];

int main()
{
    int n;
    cin >> n;
    int cur[4] = {17, 0, 0, 0}, mask = 0;
    for (int i = 0; i < 4; ++i)
    {
        cin >> target[i];
        if (cur[i] == target[i])
            mask |= 1 << i;
    }
    string order = "SOWG";
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c >> value[i];
        kind[i] = order.find(c);
        last[kind[i]] = i;
    }
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
    {
        ++cnt[mask];
        int need = 0;
        bool ok = true;
        for (int j = 0; j < 4; ++j)
        {
            if (last[j] <= r)
                need |= 1 << j;
            else if (value[last[j]] != target[j])
                ok = false;
        }
        if (ok)
        {
            for (int s = 0; s < 16; ++s)
                if ((s & need) == need)
                    ans += cnt[s];
        }
        int t = kind[r];
        if (value[r] == target[t])
            mask |= 1 << t;
        else
            mask &= ~(1 << t);
    }
    cout << ans;
}
