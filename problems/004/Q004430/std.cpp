#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
pair<point, point> s[200005];
long long countpt(point a, point b)
{
    return gcd(abs(a.x - b.x), abs(a.y - b.y)) + 1;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        point a, b;
        read(a);
        read(b);
        if (b < a)
            swap(a, b);
        s[i] = {a, b};
    }
    sort(s + 1, s + n + 1);
    point a = s[1].first, b = s[1].second;
    long long ans = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (b < s[i].first)
        {
            ans += countpt(a, b);
            a = s[i].first;
            b = s[i].second;
        }
        else
            b = max(b, s[i].second);
    }
    cout << ans + countpt(a, b) << '\n';
}
