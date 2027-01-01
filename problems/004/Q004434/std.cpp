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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point a[200005];
int main()
{
    int n;
    long long d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        read(a[i]);
    sort(a + 1, a + n + 1);
    int x = 1, y = 1, j = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (dis(a[i], a[i - 1]) > d * d)
            ++x;
        if (dis(a[i], a[j]) > d * d)
            ++y, j = i;
    }
    cout << x << ' ' << y << '\n';
}
