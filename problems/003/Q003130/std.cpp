#include <bits/stdc++.h>
using namespace std;
int p[200010], id[400010], cnt[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    long long last = 1LL * n * (n - 1) / 2;
    while (m--)
    {
        string s;
        cin >> s;
        fill(id, id + 2 * n + 2, 0);
        fill(cnt, cnt + n + 1, 0);
        int k = 0;
        long long now = 0;
        for (int i = 0; i < n; ++i)
        {
            int x = p[i] * 2 + s[i] - '0';
            if (!id[x])
                id[x] = ++k;
            p[i] = id[x];
            now += cnt[p[i]]++;
        }
        cout << k << " " << last - now << "\n";
        last = now;
    }
}
