#include <bits/stdc++.h>
using namespace std;
map<int, int> d;
int main()
{
    int n;
    cin >> n;
    long long sum = 0;
    while (n--)
    {
        int x;
        cin >> x;
        auto it = d.lower_bound(x);
        if (it == d.end() || it->first != x)
        {
            int h = -1;
            if (it != d.end())
                h = it->second;
            if (it != d.begin())
                h = max(h, prev(it)->second);
            d[x] = h + 1;
            sum += h + 1;
        }
        cout << d[x] << " " << sum << "\n";
    }
}
