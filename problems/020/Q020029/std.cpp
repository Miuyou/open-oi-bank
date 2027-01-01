#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n, id = 0;
    ll W, p, k, sum = 0, pos = 0;
    cin >> n >> W >> p >> k;
    for (int i = 1; i <= n; ++i)
    {
        ll d;
        cin >> d;
        for (int v : {1, -1})
        {
            ll c = (v == 1 ? (W - p) / d : (p - 1) / d);
            if (sum < k && k <= sum + c)
            {
                id = i;
                pos = p + v * (k - sum) * d;
            }
            p += v * c * d;
            sum += c;
        }
    }
    cout << sum << " " << id << " " << pos;
}
