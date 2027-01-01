#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t, cnt = 0;
    string s, target, ans;
    cin >> n >> t >> s >> target;
    for (int k = 0; k < 256; ++k)
    {
        string rule = bitset<8>(k).to_string(), a = s, b = s;
        for (int j = 0; j < t; ++j)
        {
            for (int i = 0; i < n; ++i)
            {
                int v = 4 * (a[(i + n - 1) % n] - '0') + 2 * (a[i] - '0') + a[(i + 1) % n] - '0';
                b[i] = rule[v];
            }
            a.swap(b);
        }
        bool ok = true;
        for (int i = 0; i < n; ++i)
        {
            if (target[i] != '?' && a[i] != target[i])
                ok = false;
        }
        if (ok)
        {
            if (!cnt)
                ans = rule;
            ++cnt;
        }
    }
    cout << cnt << "\n";
    if (cnt)
        cout << ans;
}
