#include <bits/stdc++.h>
using namespace std;
map<long long, long long> a;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int w, c;
        cin >> w >> c;
        a[w] += c;
    }
    int ans = 0;
    long long mx = 0;
    while (!a.empty())
    {
        auto [w, c] = *a.begin();
        a.erase(a.begin());
        if (c % 2)
        {
            ++ans;
            mx = w;
        }
        if (c > 1)
            a[2 * w] += c / 2;
    }
    cout << ans << " " << mx;
}
