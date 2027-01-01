#include <bits/stdc++.h>
using namespace std;
string result(bool correct, bool within)
{
    if (correct)
        return within ? "OK" : "OVER";
    return within ? "MISS" : "BOTH";
}
int main()
{
    long long w;
    int q;
    cin >> w >> q;
    while (q--)
    {
        long long n, r, c;
        int s;
        cin >> n >> r >> s >> c;
        long long d = 0;
        if (n > 1 && r > 1)
            d = s ? min(n, r) - 1 : n - 1;
        long long k = min(w, n - 1);
        long long a = n * (n - 1) / 2;
        long long b = k * (2 * n - k - 1) / 2;
        cout << d << " " << result(true, a <= c) << " " << result(w >= d, b <= c) << "\n";
    }
}
