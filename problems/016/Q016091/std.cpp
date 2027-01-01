#include <bits/stdc++.h>
using namespace std;
int power(int x, int e, int p)
{
    int ans = 1;
    while (e)
    {
        if (e & 1)
            ans = ans * x % p;
        x = x * x % p;
        e >>= 1;
    }
    return ans;
}
int main()
{
    int n, x, p;
    cin >> n >> x >> p;
    int e = 1 % (p - 1);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        e = e * 2 % (p - 1);
        int b = (x + a) % p;
        x = b ? power(b, e, p) : 0;
        cout << x << " ";
    }
}
