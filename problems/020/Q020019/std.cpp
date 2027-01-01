#include <bits/stdc++.h>
using namespace std;
int readTime()
{
    int h, m, s;
    char c;
    cin >> h >> c >> m >> c >> s;
    return h * 3600 + m * 60 + s;
}
int main()
{
    int n;
    cin >> n;
    long long t = 0, sum = 0;
    while (n--)
    {
        int a = readTime();
        char c;
        cin >> c;
        int b = readTime();
        if (b <= a)
            b += 86400;
        int y, f;
        cin >> c >> y >> c >> f;
        t += b - a;
        sum += 1LL * (b - a) * (100 * y + f);
    }
    long long cost = (sum + 1800) / 3600;
    cout << t / 86400 << "+" << setfill('0');
    cout << setw(2) << t / 3600 % 24 << ":" << setw(2) << t / 60 % 60 << ":" << setw(2) << t % 60;
    cout << " " << cost / 100 << "." << setw(2) << cost % 100;
}
