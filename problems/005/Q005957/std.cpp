#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool st[N];
int p[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
        if (!st[i])
        {
            p[++tot] = i;
            if (i <= n / i)
                for (int j = i * i; j <= n; j += i)
                    st[j] = 1;
        }
}
long long calc(long long n)
{
    int b = sqrt(n), j = tot;
    long long ans = 0;
    for (int i = 1; i <= tot; ++i)
    {
        long long t = p[i];
        if (t * t <= b && t * t * t * t <= b)
            ++ans;
        while (j > i && t * p[j] > b)
            --j;
        if (j > i)
            ans += j - i;
    }
    return ans;
}
int main()
{
    long long l, r;
    cin >> l >> r;
    init(sqrt(r));
    cout << calc(r) - calc(l - 1);
}
