#include <bits/stdc++.h>
using namespace std;
int main()
{
    int b, k;
    cin >> b >> k;
    vector<long long> a;
    for (int s = 2; s < (1 << b); ++s)
    {
        long long x = 0;
        for (int i = b - 1; i >= 0; --i)
            if (s >> i & 1)
                x = x * b + i;
        a.push_back(x);
    }
    sort(a.begin(), a.end());
    if (k > (int)a.size())
        cout << -1;
    else
        cout << a[k - 1];
}
