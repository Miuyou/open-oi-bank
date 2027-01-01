#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int c[N], emptycnt[N], twice[N];
long long total[N];
int main()
{
    int n, q;
    cin >> n >> q;
    emptycnt[1] = n - 1;
    for (int i = 2; i <= n; ++i)
    {
        emptycnt[i] = emptycnt[i - 1];
        twice[i] = twice[i - 1];
        total[i] = total[i - 1];
        if (c[i])
            continue;
        for (long long x = 1LL * i * i; x <= n; x += i)
        {
            ++total[i];
            ++c[x];
            if (c[x] == 1)
                --emptycnt[i];
            if (c[x] == 2)
                ++twice[i];
        }
    }
    while (q--)
    {
        int t;
        cin >> t;
        cout << emptycnt[t] << " " << twice[t] << " " << total[t] << "\n";
    }
}
