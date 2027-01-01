#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
map<vector<int>, int> cnt;
vector<int> key[N];
long long fixcnt[N];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        vector<pair<int, int>> a(d);
        int e = 0;
        for (int j = 0; j < d; ++j)
        {
            int x;
            cin >> x;
            e += x < 0;
            a[j] = {abs(x), j};
        }
        sort(a.begin(), a.end());
        bool odd = false;
        long long f = 1;
        int run = 0;
        for (int j = 0; j < d; ++j)
        {
            int x = a[j].first;
            key[i].push_back(x);
            if (j && x == a[j - 1].first)
                ++run;
            else
                run = 1;
            f = f * run % mod;
            if (!x)
                f = f * 2 % mod;
            if (!x || run > 1)
                odd = true;
        }
        if (odd)
        {
            key[i].push_back(2);
            fixcnt[i] = f * ((mod + 1) / 2) % mod;
        }
        else
        {
            vector<int> vis(d);
            e += d;
            for (int j = 0; j < d; ++j)
            {
                if (vis[j])
                    continue;
                --e;
                for (int k = j; !vis[k]; k = a[k].second)
                    vis[k] = 1;
            }
            key[i].push_back(e % 2);
            fixcnt[i] = 1;
        }
        ++cnt[key[i]];
    }
    for (int i = 1; i <= n; ++i)
        cout << cnt[key[i]] << " " << fixcnt[i] << "\n";
}
