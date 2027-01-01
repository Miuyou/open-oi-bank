#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n;
    ll l, r, sum = 0;
    cin >> n >> l >> r;
    while (n--)
    {
        string t;
        ll c;
        cin >> t >> c;
        int w = stoi(t.substr(1));
        ll size = 1LL << w;
        ll a = t[0] == 'S' ? -size / 2 : 0;
        ll b = a + size - 1;
        sum += c;
        l = max(l, a - sum);
        r = min(r, b - sum);
        cout << max(0LL, r - l + 1) << "\n";
    }
}
