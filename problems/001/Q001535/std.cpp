#include <bits/stdc++.h>
using namespace std;
struct node
{
    int x, y, id;
} a[200010];
int n;
bool year(node u, node v)
{
    return u.y > v.y;
}
bool floorcmp(node u, node v)
{
    return u.x < v.x;
}
void print()
{
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", a[i].id);
    }
    puts("");
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i].x, &a[i].y);
        a[i].id = i;
    }
    stable_sort(a + 1, a + n + 1, year);
    print();
    stable_sort(a + 1, a + n + 1, floorcmp);
    print();
}
