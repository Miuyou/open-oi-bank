#include <bits/stdc++.h>
using namespace std;
int main()
{
    int x, d, k, a, t, b;
    cin >> x >> d >> k >> a >> t >> b;
    int score = x;
    if (d >= k)
        score += a;
    if (x < t)
        score += b;
    if (score > 100)
        score = 100;
    cout << score;
}
