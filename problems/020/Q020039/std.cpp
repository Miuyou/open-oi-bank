#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll a[N];
map<ll, int> cnt;
int main()
{
    int n, j;
    ll T;
    cin >> n >> j >> T;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++cnt[a[i]];
    }
    ll direct = 0, temp = 0;
    for (int k = 1; k <= n; ++k)
    {
        ll x = T - a[j] - 2 * a[k];
        temp += cnt[x];
        if (k != j)
            direct += cnt[x];
        else
        {
            ll d = T - 4 * a[j];
            if (d % 2 == 0)
                direct += cnt[d / 2];
        }
    }
    cout << direct << " " << temp;
}
