#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll box[N];
map<ll, ll> a;
ll take(ll x)
{
    if (a.empty())
        return 0;
    auto it = a.upper_bound(x);
    if (it != a.begin() && prev(it)->second >= x)
        --it;
    else
    {
        if (it == a.end())
            it = a.begin();
        x = it->first;
    }
    ll l = it->first, r = it->second;
    a.erase(it);
    if (l < x)
        a[l] = x - 1;
    if (x < r)
        a[x + 1] = r;
    return x;
}
void release(ll x)
{
    ll l = x, r = x;
    auto it = a.lower_bound(x);
    if (it != a.begin() && prev(it)->second == x - 1)
    {
        l = prev(it)->first;
        a.erase(prev(it));
    }
    if (it != a.end() && it->first == x + 1)
    {
        r = it->second;
        a.erase(it);
    }
    a[l] = r;
}
int main()
{
    ll n;
    int q;
    cin >> n >> q;
    a[1] = n;
    for (int i = 1; i <= q; ++i)
    {
        int t;
        cin >> t;
        if (t == 1)
        {
            ll x;
            cin >> x;
            box[i] = take(x);
            cout << box[i] << "\n";
        }
        else
        {
            int j;
            cin >> j;
            cout << box[j] << "\n";
            if (box[j])
                release(box[j]);
            box[j] = 0;
        }
    }
}
