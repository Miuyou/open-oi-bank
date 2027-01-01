#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 2000010;
int s[N], c[N], have[M];
int main()
{
    int n, k, g = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        g = gcd(g, x);
        s[i] = s[i - 1] + x;
        if (i < n)
            have[s[i]] = 1;
    }
    long long cost = 0;
    for (int i = 1; i < n; ++i)
    {
        cin >> c[i];
        cost += c[i];
    }
    for (int d = s[n]; d > g; --d)
    {
        if (s[n] % d)
            continue;
        int cnt = 0;
        for (int j = d; j < s[n]; j += d)
            cnt += have[j];
        if (cnt < k - 1)
            continue;
        vector<int> save;
        for (int i = 1; i < n; ++i)
        {
            if (s[i] % d == 0)
                save.push_back(c[i]);
        }
        sort(save.begin(), save.end(), greater<int>());
        for (int i = 0; i < k - 1; ++i)
            cost -= save[i];
        cout << d << " " << cost;
        return 0;
    }
    cout << -1;
}
