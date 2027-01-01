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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
point p[200005];
int st[200005], top;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        read(p[i]);
        while (top >= 2 && cross(p[st[top - 1]], p[st[top]], p[i]) >= 0)
            --top;
        st[++top] = i;
    }
    printf("%d\n", top);
    for (int i = 1; i <= top; ++i)
        printf("%d%c", st[i], i == top ? '\n' : ' ');
}
