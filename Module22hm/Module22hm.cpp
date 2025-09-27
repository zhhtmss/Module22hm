#include <iostream>
#include <stdexcept>

namespace MathOperationsFractions {
    class Fraction {
    private:
        int numerator_;
		int denominator_;

        int GCD(int a, int b) {
            while (b != 0) {
                int temp = b;
                b = a % b;
                a = temp;
            }
            return a;
		}

        void simplify() {
            int gcd = GCD(numerator_, denominator_);
            numerator_ /= gcd;
            denominator_ /= gcd;
            if (denominator_ < 0) {
                numerator_ = -numerator_;
                denominator_ = -denominator_;
			}
		}
    public:
        Fraction(int num = 0, int denom = 1) : numerator_(num), denominator_(denom) {
            if (denom == 0) {
                throw std::invalid_argument("Denominator cannot be zero");
            }
            simplify();
        }
		int getNumerator() const { return numerator_; }
		int getDenominator() const { return denominator_; }

        Fraction operator+(const Fraction& other)const {
            return Fraction(numerator_ * other.denominator_ + other.numerator_ * denominator_,
				denominator_ * other.denominator_);
        }

        Fraction operator-(const Fraction& other)const {
            return Fraction(numerator_ * other.denominator_ - other.numerator_ * denominator_);
		}

        Fraction operator*(const Fraction& other) const {
			return Fraction(numerator_ * other.numerator_, denominator_ * other.denominator_);
        }

        Fraction operator/(const Fraction& other) const {
            if (other.numerator_ == 0) {
                throw std::invalid_argument("Division by zero fraction");
            }
            return Fraction(numerator_ * other.denominator_, denominator_ * other.numerator_);
		}

        bool operator==(const Fraction& other) const {
            return numerator_ == other.numerator_ && denominator_ == other.denominator_;
        }

        bool operator!=(const Fraction& other) const {
            return !(*this == other);
		}

        bool operator<(const Fraction& other) const {
            return numerator_ * other.denominator_ < other.numerator_ * denominator_;
        }
        bool operator<=(const Fraction& other) const {
            return *this < other || *this == other;
        }
        bool operator>(const Fraction& other) const {
            return !(*this <= other);
        }
        bool operator>=(const Fraction& other) const {
            return !(*this < other);
		}

        friend std::ostream& operator<<(std::ostream& os, const Fraction& frac) {
            os << frac.numerator_ << "/" << frac.denominator_;
            return os;
		}
    };
}

namespace MathOperationsGeometry {
    class Point2D {
    private:
        double x_;
		double y_;
    public:
		Point2D(double x = 0.0, double y = 0.0) : x_(x), y_(y) {}

		double getX() const { return x_; }
		double getY() const { return y_; }

        Point2D operator+(const Point2D& other) const {
            return Point2D(x_ + other.x_, y_ + other.y_);
        }

        Point2D operator-(const Point2D& other) const {
            return Point2D(x_ - other.x_, y_ - other.y_);
        }

        bool operator==(const Point2D& other) const {
            return x_ == other.x_ && y_ == other.y_;
		}
        bool operator!=(const Point2D& other) const {
            return !(*this == other);
        }

        friend std::ostream& operator<<(std::ostream& os, const Point2D& point) {
            os << "(" << point.x_ << ", " << point.y_ << ")";
            return os;
        }
    };

    class Point3D {
    private:
		double x_, y_, z_;
    public:
		Point3D(double x = 0.0, double y = 0.0, double z = 0.0) : x_(x), y_(y), z_(z) {}

		double getX() const { return x_; }
		double getY() const { return y_; }
		double getZ() const { return z_; }

        Point3D operator+(const Point3D& other) const {
            return Point3D(x_ + other.x_, y_ + other.y_, z_ + other.z_);
        }
        Point3D operator-(const Point3D& other) const {
            return Point3D(x_ - other.x_, y_ - other.y_, z_ - other.z_);
        }

        bool operator==(const Point3D& other) const {
            return x_ == other.x_ && y_ == other.y_ && z_ == other.z_;
        }
        bool operator!=(const Point3D& other) const {
            return !(*this == other);
		}

        friend std::ostream& operator<<(std::ostream& os, const Point3D& point) {
            os << "(" << point.x_ << ", " << point.y_ << ", " << point.z_ << ")";
            return os;
		}
    };
}

using MathOperationsFractions::Fraction;
using MathOperationsGeometry::Point2D;
using MathOperationsGeometry::Point3D;

void TestFractions() {
    Fraction f1(1, 2);
    Fraction f2(3, 4);
    std::cout << "Fraction Operations:\n";
	std::cout << "Fraction1: " << f1 << "\n";
	std::cout << "Fraction2: " << f2 << "\n";
    std::cout << f1 << " + " << f2 << " = " << f1 + f2 << "\n";
    std::cout << f1 << " - " << f2 << " = " << f1 - f2 << "\n";
    std::cout << f1 << " * " << f2 << " = " << f1 * f2 << "\n";
    std::cout << f1 << " / " << f2 << " = " << f1 / f2 << "\n";
	std::cout << "f1 == f2: " << (f1 == f2) << "\n";
}

void Test2DGeometry() {
	std::cout << "\n2D Point Operations:\n";
    Point2D pointA(3, 4);
    Point2D pointB(1, 2);
    Point2D pointC(-2, 3);
    Point2D pointD(0, 0);
	std::cout << "PointA: " << pointA << "\n";
	std::cout << "PointB: " << pointB << "\n";
	std::cout << "PointC: " << pointC << "\n";
	std::cout << "PointD: " << pointD << "\n";

    std::cout << "PointA + PointB = " << pointA + pointB << "\n";
    std::cout << "PointA - PointC = " << pointA - pointC << "\n";
	std::cout << "PointB == PointD: " << (pointB == pointD) << "\n";
}

void Test3DGeometry() {
    std::cout << "\n3D Point Operations:\n";
    Point3D pointA(3, 4, 5);
    Point3D pointB(1, 2, 3);
    Point3D pointC(-2, 3, 4);
    Point3D pointD(0, 0, 0);
    std::cout << "PointA: " << pointA << "\n";
    std::cout << "PointB: " << pointB << "\n";
    std::cout << "PointC: " << pointC << "\n";
    std::cout << "PointD: " << pointD << "\n";
    std::cout << "PointA + PointB = " << pointA + pointB << "\n";
    std::cout << "PointA - PointC = " << pointA - pointC << "\n";
    std::cout << "PointB == PointD: " << (pointB == pointD) << "\n";
}

void TestErrorHandLig(){
    try {
        Fraction invalidFraction(1, 0);
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught exception for zero denominator: " << e.what() << "\n";
    }
    try {
        Fraction f1(1, 2);
        Fraction f2(0, 1);
        Fraction result = f1 / f2;
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught exception for division by zero fraction: " << e.what() << "\n";
    }
}

int main()
{
	std::cout << "Module22hm Tests\n";
    TestFractions();
    Test2DGeometry();
    Test3DGeometry();
	TestErrorHandLig();
}