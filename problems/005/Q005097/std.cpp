#include <bits/stdc++.h>
using namespace std;
map<int, long long> f;
vector<int> a;
int main()
{
    int n;
    cin >> n;
    for (int i = 1, x, y; i <= n; ++i)
    {
        cin >> x >> y;
        if (!f.count(x))
            a.push_back(x);
        f[x] += y;
    }
    cout << a.size() << "\n";
    for (int x : a)
        cout << x << " " << f[x] << "\n";
}
