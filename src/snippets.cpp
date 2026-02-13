#include "snippets.h"
#include <cstdlib>
#include <algorithm>

SnippetManager::SnippetManager() {

    snippets_.push_back({
R"(#include <iostream>

int main() {
    int a = 10, b = 20;
    int sum = a + b;
    std::cout << "Sum: " << sum << std::endl;
    return 0;
})", SnippetCategory::BASICS, "Addition", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <string>

int main() {
    std::string name;
    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
    std::cout << "Hello, " << name << "!" << std::endl;
    return 0;
})", SnippetCategory::BASICS, "Hello User", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>

int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int main() {
    for (int i = 1; i <= 8; i++) {
        std::cout << i << "! = " << factorial(i) << std::endl;
    }
    return 0;
})", SnippetCategory::BASICS, "Factorial", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>

int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    for (int i = 0; i < 10; i++) {
        std::cout << fibonacci(i) << " ";
    }
    std::cout << std::endl;
    return 0;
})", SnippetCategory::BASICS, "Fibonacci", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>

bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    for (int i = 2; i <= 50; i++) {
        if (isPrime(i))
            std::cout << i << " ";
    }
    std::cout << std::endl;
    return 0;
})", SnippetCategory::BASICS, "Prime Numbers", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>

void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 5, y = 10;
    std::cout << "Before: x=" << x << " y=" << y << std::endl;
    swap(x, y);
    std::cout << "After: x=" << x << " y=" << y << std::endl;
    return 0;
})", SnippetCategory::BASICS, "Swap Values", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <string>

class Animal {
public:
    std::string name;
    Animal(std::string n) : name(n) {}
    void speak() {
        std::cout << name << " says hello!" << std::endl;
    }
};

int main() {
    Animal cat("Whiskers");
    cat.speak();
    return 0;
})", SnippetCategory::OOP, "Simple Class", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <string>

class Shape {
public:
    virtual double area() const = 0;
    virtual std::string name() const = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
    double radius_;
public:
    Circle(double r) : radius_(r) {}
    double area() const override {
        return 3.14159 * radius_ * radius_;
    }
    std::string name() const override { return "Circle"; }
};

class Rectangle : public Shape {
    double w_, h_;
public:
    Rectangle(double w, double h) : w_(w), h_(h) {}
    double area() const override { return w_ * h_; }
    std::string name() const override { return "Rectangle"; }
};

int main() {
    Circle c(5.0);
    Rectangle r(4.0, 6.0);
    std::cout << c.name() << " area: " << c.area() << std::endl;
    std::cout << r.name() << " area: " << r.area() << std::endl;
    return 0;
})", SnippetCategory::OOP, "Polymorphism", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <string>
#include <vector>

class Student {
    std::string name_;
    std::vector<int> grades_;
public:
    Student(const std::string& name) : name_(name) {}

    void addGrade(int g) { grades_.push_back(g); }

    double average() const {
        if (grades_.empty()) return 0.0;
        int sum = 0;
        for (int g : grades_) sum += g;
        return static_cast<double>(sum) / grades_.size();
    }

    void print() const {
        std::cout << name_ << ": " << average() << std::endl;
    }
};

int main() {
    Student s("Alice");
    s.addGrade(92);
    s.addGrade(85);
    s.addGrade(97);
    s.print();
    return 0;
})", SnippetCategory::OOP, "Student Class", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>

class Matrix {
    int data_[2][2];
public:
    Matrix(int a, int b, int c, int d) {
        data_[0][0] = a; data_[0][1] = b;
        data_[1][0] = c; data_[1][1] = d;
    }

    Matrix operator+(const Matrix& other) const {
        return Matrix(
            data_[0][0] + other.data_[0][0],
            data_[0][1] + other.data_[0][1],
            data_[1][0] + other.data_[1][0],
            data_[1][1] + other.data_[1][1]
        );
    }

    void print() const {
        std::cout << data_[0][0] << " " << data_[0][1] << std::endl;
        std::cout << data_[1][0] << " " << data_[1][1] << std::endl;
    }
};

int main() {
    Matrix a(1, 2, 3, 4);
    Matrix b(5, 6, 7, 8);
    Matrix c = a + b;
    c.print();
    return 0;
})", SnippetCategory::OOP, "Operator Overloading", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>

int main() {
    std::vector<int> nums = {1, 2, 3, 4, 5};
    int sum = 0;
    for (int n : nums) {
        sum += n;
    }
    std::cout << "Sum: " << sum << std::endl;
    return 0;
})", SnippetCategory::STDLIB, "Vector Sum", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> ages;
    ages["Alice"] = 30;
    ages["Bob"] = 25;
    ages["Charlie"] = 35;
    for (const auto& [name, age] : ages) {
        std::cout << name << ": " << age << std::endl;
    }
    return 0;
})", SnippetCategory::STDLIB, "Map Usage", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <algorithm>
#include <vector>

int main() {
    std::vector<int> v = {5, 3, 8, 1, 9, 2};
    std::sort(v.begin(), v.end());
    for (auto x : v) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    auto it = std::find(v.begin(), v.end(), 8);
    if (it != v.end()) {
        std::cout << "Found 8 at index " << (it - v.begin()) << std::endl;
    }
    return 0;
})", SnippetCategory::STDLIB, "Sort and Find", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>
#include <numeric>

double average(const std::vector<double>& v) {
    if (v.empty()) return 0.0;
    double sum = std::accumulate(v.begin(), v.end(), 0.0);
    return sum / v.size();
}

int main() {
    std::vector<double> grades = {92.5, 87.3, 95.0, 78.8};
    std::cout << "Average: " << average(grades) << std::endl;
    return 0;
})", SnippetCategory::STDLIB, "Accumulate", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <set>
#include <string>

int main() {
    std::set<std::string> words;
    words.insert("hello");
    words.insert("world");
    words.insert("hello");
    words.insert("foo");

    std::cout << "Unique words: " << words.size() << std::endl;
    for (const auto& w : words) {
        std::cout << w << " ";
    }
    std::cout << std::endl;
    return 0;
})", SnippetCategory::STDLIB, "Set Operations", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <stack>
#include <string>

bool isBalanced(const std::string& s) {
    std::stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            char top = st.top();
            st.pop();
            if ((c == ')' && top != '(') ||
                (c == '}' && top != '{') ||
                (c == ']' && top != '['))
                return false;
        }
    }
    return st.empty();
}

int main() {
    std::cout << isBalanced("{[()]}") << std::endl;
    std::cout << isBalanced("{[(])}") << std::endl;
    return 0;
})", SnippetCategory::STDLIB, "Bracket Matching", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <memory>

struct Node {
    int data;
    std::unique_ptr<Node> next;
    Node(int d) : data(d), next(nullptr) {}
};

int main() {
    auto head = std::make_unique<Node>(1);
    head->next = std::make_unique<Node>(2);
    head->next->next = std::make_unique<Node>(3);
    Node* curr = head.get();
    while (curr) {
        std::cout << curr->data << " ";
        curr = curr->next.get();
    }
    std::cout << std::endl;
    return 0;
})", SnippetCategory::MODERN, "Smart Pointers", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>

template <typename T>
T findMax(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    std::cout << findMax(10, 20) << std::endl;
    std::cout << findMax(3.14, 2.72) << std::endl;
    std::cout << findMax('a', 'z') << std::endl;
    return 0;
})", SnippetCategory::MODERN, "Templates", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

int main() {
    std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8};

    auto evens = std::count_if(nums.begin(), nums.end(),
        [](int n) { return n % 2 == 0; });

    std::vector<int> squared;
    std::transform(nums.begin(), nums.end(),
        std::back_inserter(squared),
        [](int n) { return n * n; });

    std::cout << "Even count: " << evens << std::endl;
    for (int s : squared) {
        std::cout << s << " ";
    }
    std::cout << std::endl;
    return 0;
})", SnippetCategory::MODERN, "Lambdas", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <optional>
#include <string>
#include <map>

std::optional<int> findAge(
    const std::map<std::string, int>& db,
    const std::string& name)
{
    auto it = db.find(name);
    if (it != db.end())
        return it->second;
    return std::nullopt;
}

int main() {
    std::map<std::string, int> people = {
        {"Alice", 30}, {"Bob", 25}
    };
    if (auto age = findAge(people, "Alice")) {
        std::cout << "Alice is " << *age << std::endl;
    }
    if (auto age = findAge(people, "Eve")) {
        std::cout << "Eve is " << *age << std::endl;
    } else {
        std::cout << "Eve not found" << std::endl;
    }
    return 0;
})", SnippetCategory::MODERN, "std::optional", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <variant>
#include <string>
#include <vector>

using Value = std::variant<int, double, std::string>;

void printValue(const Value& v) {
    std::visit([](const auto& val) {
        std::cout << val << std::endl;
    }, v);
}

int main() {
    std::vector<Value> items = {42, 3.14, std::string("hello")};
    for (const auto& item : items) {
        printValue(item);
    }
    return 0;
})", SnippetCategory::MODERN, "std::variant", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <tuple>
#include <string>

auto getStudent() {
    return std::make_tuple(std::string("Alice"), 20, 3.8);
}

int main() {
    auto [name, age, gpa] = getStudent();
    std::cout << name << ", age " << age
              << ", GPA " << gpa << std::endl;
    return 0;
})", SnippetCategory::MODERN, "Structured Bindings", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>

int binarySearch(const std::vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    std::vector<int> arr = {1, 3, 5, 7, 9, 11, 13};
    int idx = binarySearch(arr, 7);
    std::cout << "Found at index: " << idx << std::endl;
    return 0;
})", SnippetCategory::ALGORITHMS, "Binary Search", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>

void bubbleSort(std::vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    std::vector<int> arr = {64, 34, 25, 12, 22, 11, 90};
    bubbleSort(arr);
    for (int x : arr) std::cout << x << " ";
    std::cout << std::endl;
    return 0;
})", SnippetCategory::ALGORITHMS, "Bubble Sort", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <string>

std::string reverseString(const std::string& s) {
    std::string result = "";
    for (int i = s.length() - 1; i >= 0; i--) {
        result += s[i];
    }
    return result;
}

int main() {
    std::string word = "programming";
    std::cout << reverseString(word) << std::endl;
    return 0;
})", SnippetCategory::ALGORITHMS, "Reverse String", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>
#include <string>

std::vector<std::string> fizzBuzz(int n) {
    std::vector<std::string> result;
    for (int i = 1; i <= n; i++) {
        if (i % 15 == 0) result.push_back("FizzBuzz");
        else if (i % 3 == 0) result.push_back("Fizz");
        else if (i % 5 == 0) result.push_back("Buzz");
        else result.push_back(std::to_string(i));
    }
    return result;
}

int main() {
    auto results = fizzBuzz(20);
    for (const auto& s : results) {
        std::cout << s << " ";
    }
    std::cout << std::endl;
    return 0;
})", SnippetCategory::ALGORITHMS, "FizzBuzz", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>

void merge(std::vector<int>& arr, int l, int m, int r) {
    std::vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    std::vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)left.size() && j < (int)right.size()) {
        if (left[i] <= right[j]) arr[k++] = left[i++];
        else arr[k++] = right[j++];
    }
    while (i < (int)left.size()) arr[k++] = left[i++];
    while (j < (int)right.size()) arr[k++] = right[j++];
}

void mergeSort(std::vector<int>& arr, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    merge(arr, l, m, r);
}

int main() {
    std::vector<int> arr = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(arr, 0, arr.size() - 1);
    for (int x : arr) std::cout << x << " ";
    std::cout << std::endl;
    return 0;
})", SnippetCategory::ALGORITHMS, "Merge Sort", Language::CPP});

    snippets_.push_back({
R"(#include <iostream>
#include <vector>
#include <climits>

int maxSubarraySum(const std::vector<int>& arr) {
    int maxSoFar = INT_MIN;
    int maxEndingHere = 0;
    for (int x : arr) {
        maxEndingHere += x;
        if (maxSoFar < maxEndingHere)
            maxSoFar = maxEndingHere;
        if (maxEndingHere < 0)
            maxEndingHere = 0;
    }
    return maxSoFar;
}

int main() {
    std::vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    std::cout << "Max subarray sum: " << maxSubarraySum(arr) << std::endl;
    return 0;
})", SnippetCategory::ALGORITHMS, "Kadane's Algorithm", Language::CPP});

    snippets_.push_back({
R"(fn main() {
    let a = 10;
    let b = 20;
    let sum = a + b;
    println!("Sum: {}", sum);
})", SnippetCategory::BASICS, "Addition", Language::RUST});

    snippets_.push_back({
R"(fn factorial(n: u64) -> u64 {
    if n <= 1 {
        return 1;
    }
    n * factorial(n - 1)
}

fn main() {
    for i in 1..=8 {
        println!("{}! = {}", i, factorial(i));
    }
})", SnippetCategory::BASICS, "Factorial", Language::RUST});

    snippets_.push_back({
R"(struct Circle {
    radius: f64,
}

struct Rectangle {
    width: f64,
    height: f64,
}

trait Shape {
    fn area(&self) -> f64;
    fn name(&self) -> &str;
}

impl Shape for Circle {
    fn area(&self) -> f64 {
        std::f64::consts::PI * self.radius * self.radius
    }
    fn name(&self) -> &str { "Circle" }
}

impl Shape for Rectangle {
    fn area(&self) -> f64 { self.width * self.height }
    fn name(&self) -> &str { "Rectangle" }
}

fn main() {
    let c = Circle { radius: 5.0 };
    let r = Rectangle { width: 4.0, height: 6.0 };
    println!("{} area: {:.2}", c.name(), c.area());
    println!("{} area: {:.2}", r.name(), r.area());
})", SnippetCategory::OOP, "Traits", Language::RUST});

    snippets_.push_back({
R"(struct Student {
    name: String,
    grades: Vec<f64>,
}

impl Student {
    fn new(name: &str) -> Self {
        Student {
            name: name.to_string(),
            grades: Vec::new(),
        }
    }

    fn add_grade(&mut self, grade: f64) {
        self.grades.push(grade);
    }

    fn average(&self) -> f64 {
        if self.grades.is_empty() {
            return 0.0;
        }
        let sum: f64 = self.grades.iter().sum();
        sum / self.grades.len() as f64
    }
}

fn main() {
    let mut s = Student::new("Alice");
    s.add_grade(92.0);
    s.add_grade(85.0);
    s.add_grade(97.0);
    println!("{}: {:.1}", s.name, s.average());
})", SnippetCategory::OOP, "Struct Methods", Language::RUST});

    snippets_.push_back({
R"(use std::collections::HashMap;

fn main() {
    let mut ages: HashMap<&str, i32> = HashMap::new();
    ages.insert("Alice", 30);
    ages.insert("Bob", 25);
    ages.insert("Charlie", 35);

    for (name, age) in &ages {
        println!("{}: {}", name, age);
    }

    if let Some(age) = ages.get("Alice") {
        println!("Alice is {} years old", age);
    }
})", SnippetCategory::STDLIB, "HashMap", Language::RUST});

    snippets_.push_back({
R"(use std::collections::HashSet;

fn main() {
    let mut words = HashSet::new();
    words.insert("hello");
    words.insert("world");
    words.insert("hello");
    words.insert("foo");

    println!("Unique words: {}", words.len());
    for w in &words {
        print!("{} ", w);
    }
    println!();
})", SnippetCategory::STDLIB, "HashSet", Language::RUST});

    snippets_.push_back({
R"(fn find_age(name: &str) -> Option<i32> {
    let people = vec![
        ("Alice", 30),
        ("Bob", 25),
    ];
    for (n, age) in people {
        if n == name {
            return Some(age);
        }
    }
    None
}

fn main() {
    match find_age("Alice") {
        Some(age) => println!("Alice is {}", age),
        None => println!("Not found"),
    }

    if let Some(age) = find_age("Eve") {
        println!("Eve is {}", age);
    } else {
        println!("Eve not found");
    }
})", SnippetCategory::MODERN, "Option & Match", Language::RUST});

    snippets_.push_back({
R"(#[derive(Debug)]
enum Shape {
    Circle(f64),
    Rectangle(f64, f64),
    Triangle(f64, f64),
}

fn area(shape: &Shape) -> f64 {
    match shape {
        Shape::Circle(r) => std::f64::consts::PI * r * r,
        Shape::Rectangle(w, h) => w * h,
        Shape::Triangle(b, h) => 0.5 * b * h,
    }
}

fn main() {
    let shapes = vec![
        Shape::Circle(5.0),
        Shape::Rectangle(4.0, 6.0),
        Shape::Triangle(3.0, 8.0),
    ];
    for s in &shapes {
        println!("{:?} -> area: {:.2}", s, area(s));
    }
})", SnippetCategory::MODERN, "Enums & Pattern Matching", Language::RUST});

    snippets_.push_back({
R"(fn binary_search(arr: &[i32], target: i32) -> Option<usize> {
    let mut left = 0;
    let mut right = arr.len();
    while left < right {
        let mid = left + (right - left) / 2;
        if arr[mid] == target {
            return Some(mid);
        } else if arr[mid] < target {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    None
}

fn main() {
    let arr = vec![1, 3, 5, 7, 9, 11, 13];
    match binary_search(&arr, 7) {
        Some(idx) => println!("Found at index: {}", idx),
        None => println!("Not found"),
    }
})", SnippetCategory::ALGORITHMS, "Binary Search", Language::RUST});

    snippets_.push_back({
R"(fn fizz_buzz(n: u32) -> Vec<String> {
    (1..=n).map(|i| {
        match (i % 3, i % 5) {
            (0, 0) => "FizzBuzz".to_string(),
            (0, _) => "Fizz".to_string(),
            (_, 0) => "Buzz".to_string(),
            _ => i.to_string(),
        }
    }).collect()
}

fn main() {
    let results = fizz_buzz(20);
    for s in &results {
        print!("{} ", s);
    }
    println!();
})", SnippetCategory::ALGORITHMS, "FizzBuzz", Language::RUST});

    snippets_.push_back({
R"PY(def factorial(n):
    if n <= 1:
        return 1
    return n * factorial(n - 1)

for i in range(1, 9):
    print(f"{i}! = {factorial(i)}"))PY", SnippetCategory::BASICS, "Factorial", Language::PYTHON});

    snippets_.push_back({
R"PY(def is_prime(n):
    if n < 2:
        return False
    for i in range(2, int(n**0.5) + 1):
        if n % i == 0:
            return False
    return True

primes = [x for x in range(2, 51) if is_prime(x)]
print("Primes:", primes))PY", SnippetCategory::BASICS, "Prime Numbers", Language::PYTHON});

    snippets_.push_back({
R"PY(from abc import ABC, abstractmethod
import math

class Shape(ABC):
    @abstractmethod
    def area(self):
        pass

    @abstractmethod
    def name(self):
        pass

class Circle(Shape):
    def __init__(self, radius):
        self.radius = radius

    def area(self):
        return math.pi * self.radius ** 2

    def name(self):
        return "Circle"

class Rectangle(Shape):
    def __init__(self, width, height):
        self.width = width
        self.height = height

    def area(self):
        return self.width * self.height

    def name(self):
        return "Rectangle"

shapes = [Circle(5.0), Rectangle(4.0, 6.0)]
for s in shapes:
    print(f"{s.name()} area: {s.area():.2f}"))PY", SnippetCategory::OOP, "Abstract Classes", Language::PYTHON});

    snippets_.push_back({
R"PY(class Student:
    def __init__(self, name):
        self.name = name
        self.grades = []

    def add_grade(self, grade):
        self.grades.append(grade)

    def average(self):
        if not self.grades:
            return 0.0
        return sum(self.grades) / len(self.grades)

    def __repr__(self):
        return f"Student({self.name}, avg={self.average():.1f})"

students = [Student("Alice"), Student("Bob")]
students[0].add_grade(92)
students[0].add_grade(85)
students[1].add_grade(78)
students[1].add_grade(90)

for s in students:
    print(s))PY", SnippetCategory::OOP, "Student Class", Language::PYTHON});

    snippets_.push_back({
R"PY(from collections import Counter, defaultdict

words = "the quick brown fox jumps over the lazy dog the fox".split()

word_count = Counter(words)
print("Most common:", word_count.most_common(3))

grouped = defaultdict(list)
for word in words:
    grouped[len(word)].append(word)

for length, group in sorted(grouped.items()):
    print(f"Length {length}: {group}"))PY", SnippetCategory::STDLIB, "Collections", Language::PYTHON});

    snippets_.push_back({
R"PY(from pathlib import Path
import json

data = {
    "name": "Alice",
    "age": 30,
    "scores": [92, 85, 97],
}

json_str = json.dumps(data, indent=2)
print("JSON output:")
print(json_str)

parsed = json.loads(json_str)
print(f"\nName: {parsed['name']}")
print(f"Average score: {sum(parsed['scores']) / len(parsed['scores']):.1f}"))PY", SnippetCategory::STDLIB, "JSON Handling", Language::PYTHON});

    snippets_.push_back({
R"PY(from dataclasses import dataclass, field
from typing import List

@dataclass
class Student:
    name: str
    age: int
    grades: List[float] = field(default_factory=list)

    @property
    def average(self) -> float:
        return sum(self.grades) / len(self.grades) if self.grades else 0.0

    def __str__(self) -> str:
        return f"{self.name} (age {self.age}), avg: {self.average:.1f}"

students = [
    Student("Alice", 20, [92.0, 85.0, 97.0]),
    Student("Bob", 22, [78.0, 90.0, 82.0]),
]

for s in sorted(students, key=lambda x: x.average, reverse=True):
    print(s))PY", SnippetCategory::MODERN, "Dataclasses", Language::PYTHON});

    snippets_.push_back({
R"PY(def fibonacci():
    a, b = 0, 1
    while True:
        yield a
        a, b = b, a + b

def take(n, gen):
    return [next(gen) for _ in range(n)]

fib = fibonacci()
print("First 10 Fibonacci:", take(10, fib))

squares = (x * x for x in range(10))
evens = [s for s in squares if s % 2 == 0]
print("Even squares:", evens))PY", SnippetCategory::MODERN, "Generators", Language::PYTHON});

    snippets_.push_back({
R"PY(def binary_search(arr, target):
    left, right = 0, len(arr) - 1
    while left <= right:
        mid = left + (right - left) // 2
        if arr[mid] == target:
            return mid
        elif arr[mid] < target:
            left = mid + 1
        else:
            right = mid - 1
    return -1

arr = [1, 3, 5, 7, 9, 11, 13]
idx = binary_search(arr, 7)
print(f"Found at index: {idx}"))PY", SnippetCategory::ALGORITHMS, "Binary Search", Language::PYTHON});

    snippets_.push_back({
R"PY(def merge_sort(arr):
    if len(arr) <= 1:
        return arr
    mid = len(arr) // 2
    left = merge_sort(arr[:mid])
    right = merge_sort(arr[mid:])
    return merge(left, right)

def merge(left, right):
    result = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    result.extend(left[i:])
    result.extend(right[j:])
    return result

arr = [38, 27, 43, 3, 9, 82, 10]
print("Sorted:", merge_sort(arr)))PY", SnippetCategory::ALGORITHMS, "Merge Sort", Language::PYTHON});

    snippets_.push_back({
R"(function factorial(n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

for (let i = 1; i <= 8; i++) {
    console.log(`${i}! = ${factorial(i)}`);
})", SnippetCategory::BASICS, "Factorial", Language::JAVASCRIPT});

    snippets_.push_back({
R"(function fibonacci(n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

const results = [];
for (let i = 0; i < 10; i++) {
    results.push(fibonacci(i));
}
console.log("Fibonacci:", results.join(", "));)", SnippetCategory::BASICS, "Fibonacci", Language::JAVASCRIPT});

    snippets_.push_back({
R"(class Shape {
    area() {
        throw new Error("Not implemented");
    }
    name() {
        throw new Error("Not implemented");
    }
}

class Circle extends Shape {
    constructor(radius) {
        super();
        this.radius = radius;
    }
    area() {
        return Math.PI * this.radius ** 2;
    }
    name() { return "Circle"; }
}

class Rectangle extends Shape {
    constructor(width, height) {
        super();
        this.width = width;
        this.height = height;
    }
    area() { return this.width * this.height; }
    name() { return "Rectangle"; }
}

const shapes = [new Circle(5), new Rectangle(4, 6)];
shapes.forEach(s => {
    console.log(`${s.name()} area: ${s.area().toFixed(2)}`);
});)", SnippetCategory::OOP, "Classes", Language::JAVASCRIPT});

    snippets_.push_back({
R"(class Student {
    constructor(name) {
        this.name = name;
        this.grades = [];
    }

    addGrade(grade) {
        this.grades.push(grade);
    }

    get average() {
        if (this.grades.length === 0) return 0;
        const sum = this.grades.reduce((a, b) => a + b, 0);
        return sum / this.grades.length;
    }

    toString() {
        return `${this.name}: ${this.average.toFixed(1)}`;
    }
}

const s = new Student("Alice");
s.addGrade(92);
s.addGrade(85);
s.addGrade(97);
console.log(s.toString());)", SnippetCategory::OOP, "Student Class", Language::JAVASCRIPT});

    snippets_.push_back({
R"(const words = "the quick brown fox jumps over the lazy dog the fox".split(" ");

const wordCount = words.reduce((acc, word) => {
    acc[word] = (acc[word] || 0) + 1;
    return acc;
}, {});

const sorted = Object.entries(wordCount)
    .sort((a, b) => b[1] - a[1]);

console.log("Word frequencies:");
sorted.forEach(([word, count]) => {
    console.log(`  ${word}: ${count}`);
});)", SnippetCategory::STDLIB, "Array Methods", Language::JAVASCRIPT});

    snippets_.push_back({
R"(const users = new Map();
users.set("alice", { age: 30, role: "admin" });
users.set("bob", { age: 25, role: "user" });
users.set("charlie", { age: 35, role: "user" });

const admins = [...users.entries()]
    .filter(([_, user]) => user.role === "admin")
    .map(([name, _]) => name);

console.log("Admins:", admins);
console.log("Total users:", users.size);

const uniqueRoles = new Set(
    [...users.values()].map(u => u.role)
);
console.log("Roles:", [...uniqueRoles]);)", SnippetCategory::STDLIB, "Map & Set", Language::JAVASCRIPT});

    snippets_.push_back({
R"(async function fetchUser(id) {
    return new Promise((resolve) => {
        setTimeout(() => {
            resolve({ id, name: `User ${id}`, active: id % 2 === 0 });
        }, 100);
    });
}

async function main() {
    const ids = [1, 2, 3, 4, 5];
    const users = await Promise.all(ids.map(fetchUser));

    const active = users.filter(u => u.active);
    console.log("Active users:");
    active.forEach(u => console.log(`  ${u.name}`));
}

main();)", SnippetCategory::MODERN, "Async/Await", Language::JAVASCRIPT});

    snippets_.push_back({
R"(const { name, age, ...rest } = {
    name: "Alice",
    age: 30,
    role: "admin",
    active: true,
};

console.log(`${name}, ${age}`);
console.log("Rest:", rest);

const arr = [1, 2, 3, 4, 5];
const [first, second, ...remaining] = arr;
console.log(`First: ${first}, Second: ${second}`);
console.log("Remaining:", remaining);

const merged = { name, age, ...rest, updated: true };
console.log("Merged:", merged);)", SnippetCategory::MODERN, "Destructuring & Spread", Language::JAVASCRIPT});

    snippets_.push_back({
R"(function binarySearch(arr, target) {
    let left = 0;
    let right = arr.length - 1;
    while (left <= right) {
        const mid = Math.floor((left + right) / 2);
        if (arr[mid] === target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

const arr = [1, 3, 5, 7, 9, 11, 13];
const idx = binarySearch(arr, 7);
console.log(`Found at index: ${idx}`);)", SnippetCategory::ALGORITHMS, "Binary Search", Language::JAVASCRIPT});

    snippets_.push_back({
R"(function fizzBuzz(n) {
    return Array.from({ length: n }, (_, i) => {
        const num = i + 1;
        if (num % 15 === 0) return "FizzBuzz";
        if (num % 3 === 0) return "Fizz";
        if (num % 5 === 0) return "Buzz";
        return String(num);
    });
}

const results = fizzBuzz(20);
console.log(results.join(" "));)", SnippetCategory::ALGORITHMS, "FizzBuzz", Language::JAVASCRIPT});

    snippets_.push_back({
R"(public class Factorial {
    static int factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }

    public static void main(String[] args) {
        for (int i = 1; i <= 8; i++) {
            System.out.println(i + "! = " + factorial(i));
        }
    }
})", SnippetCategory::BASICS, "Factorial", Language::JAVA});

    snippets_.push_back({
R"(public class PrimeNumbers {
    static boolean isPrime(int n) {
        if (n < 2) return false;
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) return false;
        }
        return true;
    }

    public static void main(String[] args) {
        for (int i = 2; i <= 50; i++) {
            if (isPrime(i)) {
                System.out.print(i + " ");
            }
        }
        System.out.println();
    }
})", SnippetCategory::BASICS, "Prime Numbers", Language::JAVA});

    snippets_.push_back({
R"(abstract class Shape {
    abstract double area();
    abstract String name();
}

class Circle extends Shape {
    private double radius;
    Circle(double r) { this.radius = r; }
    double area() { return Math.PI * radius * radius; }
    String name() { return "Circle"; }
}

class Rectangle extends Shape {
    private double width, height;
    Rectangle(double w, double h) { width = w; height = h; }
    double area() { return width * height; }
    String name() { return "Rectangle"; }
}

public class Shapes {
    public static void main(String[] args) {
        Shape[] shapes = { new Circle(5.0), new Rectangle(4.0, 6.0) };
        for (Shape s : shapes) {
            System.out.printf("%s area: %.2f%n", s.name(), s.area());
        }
    }
})", SnippetCategory::OOP, "Abstract Classes", Language::JAVA});

    snippets_.push_back({
R"(import java.util.ArrayList;
import java.util.List;

class Student {
    private String name;
    private List<Integer> grades;

    Student(String name) {
        this.name = name;
        this.grades = new ArrayList<>();
    }

    void addGrade(int grade) {
        grades.add(grade);
    }

    double average() {
        if (grades.isEmpty()) return 0.0;
        int sum = 0;
        for (int g : grades) sum += g;
        return (double) sum / grades.size();
    }

    public String toString() {
        return String.format("%s: %.1f", name, average());
    }
}

public class StudentTest {
    public static void main(String[] args) {
        Student s = new Student("Alice");
        s.addGrade(92);
        s.addGrade(85);
        s.addGrade(97);
        System.out.println(s);
    }
})", SnippetCategory::OOP, "Student Class", Language::JAVA});

    snippets_.push_back({
R"(import java.util.HashMap;
import java.util.Map;

public class MapExample {
    public static void main(String[] args) {
        Map<String, Integer> ages = new HashMap<>();
        ages.put("Alice", 30);
        ages.put("Bob", 25);
        ages.put("Charlie", 35);

        for (Map.Entry<String, Integer> entry : ages.entrySet()) {
            System.out.println(entry.getKey() + ": " + entry.getValue());
        }

        ages.getOrDefault("Dave", -1);
        System.out.println("Contains Alice: " + ages.containsKey("Alice"));
    }
})", SnippetCategory::STDLIB, "HashMap", Language::JAVA});

    snippets_.push_back({
R"(import java.util.Arrays;
import java.util.List;
import java.util.stream.Collectors;

public class StreamExample {
    public static void main(String[] args) {
        List<Integer> nums = Arrays.asList(1, 2, 3, 4, 5, 6, 7, 8);

        long evenCount = nums.stream()
            .filter(n -> n % 2 == 0)
            .count();

        List<Integer> squared = nums.stream()
            .map(n -> n * n)
            .collect(Collectors.toList());

        System.out.println("Even count: " + evenCount);
        System.out.println("Squared: " + squared);
    }
})", SnippetCategory::STDLIB, "Streams", Language::JAVA});

    snippets_.push_back({
R"(import java.util.Optional;
import java.util.Map;

public class OptionalExample {
    static Optional<Integer> findAge(Map<String, Integer> db, String name) {
        return Optional.ofNullable(db.get(name));
    }

    public static void main(String[] args) {
        Map<String, Integer> people = Map.of("Alice", 30, "Bob", 25);

        findAge(people, "Alice").ifPresent(
            age -> System.out.println("Alice is " + age)
        );

        String result = findAge(people, "Eve")
            .map(age -> "Eve is " + age)
            .orElse("Eve not found");
        System.out.println(result);
    }
})", SnippetCategory::MODERN, "Optional", Language::JAVA});

    snippets_.push_back({
R"(import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

record Person(String name, int age, String city) {}

public class RecordExample {
    public static void main(String[] args) {
        List<Person> people = List.of(
            new Person("Alice", 30, "NYC"),
            new Person("Bob", 25, "LA"),
            new Person("Charlie", 35, "NYC"),
            new Person("Diana", 28, "LA")
        );

        Map<String, List<Person>> byCity = people.stream()
            .collect(Collectors.groupingBy(Person::city));

        byCity.forEach((city, residents) -> {
            System.out.println(city + ":");
            residents.forEach(p ->
                System.out.printf("  %s (age %d)%n", p.name(), p.age())
            );
        });
    }
})", SnippetCategory::MODERN, "Records & Streams", Language::JAVA});

    snippets_.push_back({
R"(public class BinarySearch {
    static int binarySearch(int[] arr, int target) {
        int left = 0, right = arr.length - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) return mid;
            else if (arr[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    public static void main(String[] args) {
        int[] arr = {1, 3, 5, 7, 9, 11, 13};
        int idx = binarySearch(arr, 7);
        System.out.println("Found at index: " + idx);
    }
})", SnippetCategory::ALGORITHMS, "Binary Search", Language::JAVA});

    snippets_.push_back({
R"(import java.util.ArrayList;
import java.util.List;

public class FizzBuzz {
    static List<String> fizzBuzz(int n) {
        List<String> result = new ArrayList<>();
        for (int i = 1; i <= n; i++) {
            if (i % 15 == 0) result.add("FizzBuzz");
            else if (i % 3 == 0) result.add("Fizz");
            else if (i % 5 == 0) result.add("Buzz");
            else result.add(String.valueOf(i));
        }
        return result;
    }

    public static void main(String[] args) {
        List<String> results = fizzBuzz(20);
        System.out.println(String.join(" ", results));
    }
})", SnippetCategory::ALGORITHMS, "FizzBuzz", Language::JAVA});
}

bool SnippetManager::matches(const Snippet& s, SnippetCategory cat, Difficulty diff, Language lang) const {
    if (s.language != lang)
        return false;

    if (cat != SnippetCategory::ALL && s.category != cat)
        return false;

    if (diff != Difficulty::ANY) {
        int len = (int)s.code.size();
        switch (diff) {
            case Difficulty::SHORT:  if (len >= 200) return false; break;
            case Difficulty::MEDIUM: if (len < 200 || len > 400) return false; break;
            case Difficulty::LONG:   if (len <= 400) return false; break;
            default: break;
        }
    }
    return true;
}

int SnippetManager::count(SnippetCategory cat, Difficulty diff, Language lang) const {
    int c = 0;
    for (const auto& s : snippets_) {
        if (matches(s, cat, diff, lang)) c++;
    }
    return c;
}

const Snippet& SnippetManager::get_random(SnippetCategory cat, Difficulty diff, Language lang) const {
    // Collect matching
    std::vector<int> indices;
    for (int i = 0; i < (int)snippets_.size(); i++) {
        if (matches(snippets_[i], cat, diff, lang))
            indices.push_back(i);
    }

    // Fallback to all snippets of this language if nothing matches category+difficulty
    if (indices.empty()) {
        for (int i = 0; i < (int)snippets_.size(); i++) {
            if (snippets_[i].language == lang)
                indices.push_back(i);
        }
    }

    // Ultimate fallback to any snippet
    if (indices.empty()) {
        return snippets_[std::rand() % snippets_.size()];
    }

    return snippets_[indices[std::rand() % indices.size()]];
}
