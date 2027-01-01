#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        long long w;
        cin >> a >> w;
        for (int j = i; j >= 0; --j)
        {
            long long t = 1LL << 60;
            if (j)
                t = f[j - 1] + w * abs(j - a);
            if (j < i)
                t = min(t, f[j] + w * abs(n - i + j + 1 - a));
            f[j] = t;
        }
    }
    cout << *min_element(f, f + n + 1);
}
