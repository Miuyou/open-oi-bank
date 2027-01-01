#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll cnt[10];
int main()
{
    int q;
    cin >> q;
    vector<pair<ll, int>> event;
    for (int i = 0; i < q; ++i)
    {
        ll l, r;
        int d;
        cin >> l >> r >> d;
        event.push_back({l, d});
        event.push_back({r + 1, -d});
    }
    sort(event.begin(), event.end());
    ll pos = 1;
    int sum = 0, carry = 0;
    for (auto [p, d] : event)
    {
        ll len = p - pos;
        while (len > 0)
        {
            int x = sum + carry;
            if (x / 10 == carry)
            {
                cnt[x % 10] += len;
                break;
            }
            ++cnt[x % 10];
            carry = x / 10;
            --len;
        }
        sum += d;
        pos = p;
    }
    while (carry)
    {
        ++cnt[carry % 10];
        carry /= 10;
    }
    for (int i = 0; i <= 9; ++i)
        cout << cnt[i] << (i == 9 ? '\n' : ' ');
}
