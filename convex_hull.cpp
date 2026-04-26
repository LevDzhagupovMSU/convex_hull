#include <iostream>
#include <cmath>
#include <initializer_list>
#include <stack>
#include <algorithm>
#include <vector>


namespace convex_hull{
struct set{       // инвариант: надо чтобы points был отсортированы в порядке возврастания полярного угла относ p0
    struct point{ // (если углы совпадают, тогда сортируется по расстоянию)
        int x, y;

        point() : x{0}, y{0} {};

        point(int x_, int y_) : x(x_), y(y_) {};

        friend std::ostream& operator<<(std::ostream& os, const point& p);
        friend bool operator==(const point& p1, const point& p2);
    };
private:
    point pivot;
    std::vector<point> points;

    double dist(const point& p1) const{
        return sqrt(pow(pivot.x - p1.x, 2) + pow(pivot.y - p1.y, 2));
    };

    double thetta(const point& p) const{
        return atan2(p.y - pivot.y, p.x - pivot.x);
    };

public:
    set(std::initializer_list<point> list) {
        points.reserve(list.size());

        pivot = *list.begin();
        for(const auto& elem : list){
            points.push_back(elem);

            if(pivot.y > elem.y)
                pivot = elem;

            if(pivot.y == elem.y && pivot.x > elem.x)
                pivot = elem;
        }

        auto pivot_it = std::find(points.begin(), points.end(), pivot);
        points.erase(pivot_it);

        std::sort(points.begin(), points.end(), [this](const point& p1, const point& p2){
            if(thetta(p1) != thetta(p2)) 
                return thetta(p1) < thetta(p2); 

            return dist(p1) < dist(p2);
        });
    };

    const point& get_pivot() const{
        return pivot;
    }

    void print() const{
        std::cout << "pivot: " << pivot << std::endl;
        for(const auto& elem : points){
            std::cout << elem << " ";
        }
        std::cout << std::endl;
    };

    size_t size() const{
        return points.size() + 1;
    }

    friend std::stack<point> convex_hull(const set& Q);
};

std::ostream& operator<<(std::ostream& os, const set::point& p){
    return os << "(" << p.x << "," << p.y << ")";
}

bool operator==(const set::point& p1, const set::point& p2){
    return (p1.x == p2.x) && (p1.y == p2.y);
}

set::point next_to_top(std::stack<set::point>& st){
    auto cur = st.top();
    st.pop();
    auto res = st.top();
    st.push(cur);

    return res;
}

bool left_turn(const set::point& a, const set::point& b, const set::point& c){
    set::point u{b.x - a.x, b.y - a.y};
    set::point v{c.x - b.x, c.y - b.y};

    return u.x * v.y - u.y * v.x > 0;
}

std::stack<set::point> convex_hull(const set& Q){
    if(Q.size() < 2) return {};

    std::stack<set::point> st;

    st.push(Q.get_pivot());
    st.push(Q.points[0]);

    for(int i = 1; i < Q.points.size(); ++i){
        while(st.size() >= 2 && !left_turn(next_to_top(st), st.top(), Q.points[i])){
            st.pop();
        }

        st.push(Q.points[i]);
    }

    return st;
}

}
int main(){
    convex_hull::set Q = {{0,0}, {1, 0},
             {2,0},
             {3, 0},
             {0, 1},
             {-1, 0}};

    //Q.print();

    auto st = convex_hull::convex_hull(Q);
    auto st_copy(st);
    while(!st_copy.empty()){
        auto p = st_copy.top();
        st_copy.pop();
        std::cout << p << " ";
    }

    return 0;
}