#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int diff[N];
void add(int l, int r)
{
    ++diff[l];
    --diff[r];
}
int main()
{
    int n, m, p, q;
    cin >> n >> m >> p >> q;
    for (int i = 1; i <= n; ++i)
    {
        int s, d;
        cin >> s >> d;
        if (s + d <= p)
            add(s, s + d);
        else
        {
            add(s, p);
            add(0, s + d - p);
        }
    }
    vector<int> a;
    int cnt = 0;
    for (int i = 0; i < p; ++i)
    {
        cnt += diff[i];
        if (cnt >= m)
            a.push_back(i);
    }
    int c = a.size();
    while (q--)
    {
        ll t, k;
        cin >> t >> k;
        if (!c)
        {
            cout << -1 << "\n";
            continue;
        }
        ll j = lower_bound(a.begin(), a.end(), t % p) - a.begin();
        ll z = j + k - 1;
        cout << (t / p + z / c) * p + a[z % c] << "\n";
    }
}
