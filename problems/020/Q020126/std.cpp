#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    long long s = 0;
    int mx = p[n], pos = 0;
    for (int i = n - 1; i >= 1; --i)
    {
        if (p[i] < mx && s)
        {
            pos = i;
            break;
        }
        if (p[i] > mx)
        {
            s += n - i;
            mx = p[i];
        }
        else if (p[i] > p[i + 1])
        {
            for (int j = i + 1; j <= n && p[j] < p[i]; ++j)
                ++s;
        }
    }
    if (!pos)
    {
        cout << -1 << "\n";
        return 0;
    }
    int y = mx;
    for (int j = pos + 1; j <= n; ++j)
        if (p[j] > p[pos])
            y = min(y, p[j]);
    p[pos] = y;
    vector<int> a, used(n + 1);
    for (int i = 1; i <= pos; ++i)
        used[p[i]] = 1;
    for (int i = 1; i <= n; ++i)
        if (!used[i])
            a.push_back(i);
    --s;
    int m = a.size();
    for (int i = 0; i < m; ++i)
    {
        long long cap = 1LL * (m - i - 1) * (m - i - 2) / 2;
        if (s <= cap)
            p[++pos] = a[i];
        else
        {
            int k = i + s - cap;
            p[++pos] = a[k];
            for (int j = m - 1; j >= i; --j)
                if (j != k)
                    p[++pos] = a[j];
            break;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << p[i] << (i == n ? '\n' : ' ');
}
