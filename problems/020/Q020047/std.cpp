#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    string line;
    ll sum = 0, low = 0;
    int cnt = 0;
    while (getline(cin, line))
    {
        istringstream in(line);
        int k;
        while (in >> k)
        {
            ll s = 0, p = 0;
            int i = 0;
            ll x;
            while (i < k && in >> x)
            {
                s += x;
                p = min(p, s);
                ++i;
            }
            if (i < k)
                break;
            low = min(low, sum + p);
            sum += s;
            ++cnt;
        }
    }
    cout << cnt << " " << -low << " " << sum - low;
}
