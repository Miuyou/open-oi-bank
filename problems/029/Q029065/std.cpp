#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
int n, p[N];
struct screen
{
    int x, y;
    bool operator!=(const screen &a) const
    {
        return x != a.x || y != a.y;
    }
};
screen step(screen a)
{
    return {a.y, p[(a.x + a.y) % n]};
}
int main()
{
    screen h;
    cin >> n >> h.x >> h.y;
    for (int i = 0; i < n; ++i)
        cin >> p[i];
    screen a = h, b = h;
    do
    {
        a = step(a);
        b = step(step(b));
    } while (a != b);
    a = h;
    int tail = 0;
    while (a != b)
    {
        a = step(a);
        b = step(b);
        ++tail;
    }
    int len = 0;
    do
    {
        b = step(b);
        ++len;
    } while (a != b);
    cout << a.x << " " << a.y << " " << tail << " " << len << "\n";
}
