#include <bits/stdc++.h>
using namespace std;
long long last[500010];
int main()
{
    int n, c = 0;
    long long s, k;
    cin >> n >> s >> k;
    long long base = 0, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        scanf("%lld", &a);
        base += min(a, s - 1);
        if (a >= s)
        {
            t += a / s - 1;
            last[++c] = a % s + 1;
        }
    }
    if (t + c < k)
    {
        cout << "-1\n";
        return 0;
    }
    long long u = min(t, k - 1);
    base += u * s;
    sort(last + 1, last + c + 1, greater<long long>());
    for (int i = 1; i < k - u; ++i)
        base += last[i];
    cout << base + 1 << "\n";
}
