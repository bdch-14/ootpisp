#include "Figures.hpp"
#include "MathUtils.hpp"
#include <cmath>

namespace core {

// ─── Rectangle 
Rectangle::Rectangle(float width, float height) : m_width(width), m_height(height) {
    figureName = "Rectangle";
    m_vertices = {
        {-width / 2.f, -height / 2.f},
        {width / 2.f, -height / 2.f},
        {width / 2.f, height / 2.f},
        {-width / 2.f, height / 2.f}
    };
    edges.resize(4);
}

const char* Rectangle::getSideName(int idx) const {
    static const char* n[] = {"Top", "Right", "Bottom", "Left"};
    return (idx >= 0 && idx < 4) ? n[idx] : "Side";
}

void Rectangle::setSideLengths(const std::vector<float>& lengths) {
    if (lengths.size() < 4) return;
    float top = std::max(1.f, lengths[0]);
    float left = std::max(1.f, lengths[3]);
    m_width = top;
    m_height = left;
    m_vertices = {
        {-m_width / 2.f, -m_height / 2.f},
        {m_width / 2.f, -m_height / 2.f},
        {m_width / 2.f, m_height / 2.f},
        {-m_width / 2.f, m_height / 2.f}
    };
}

std::unique_ptr<Figure> Rectangle::clone() const {
    auto copy = std::make_unique<Rectangle>(m_width, m_height);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    copy->lockedSides = lockedSides;
    copy->lockedLengths = lockedLengths;
    copy->m_vertices = m_vertices;
    return copy;
}

void Rectangle::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "width " << m_width << "\n";
    out << pad << "height " << m_height << "\n";
}

bool Rectangle::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "width") {
        float w; in >> w;
        setDimensions(w, m_height);
        return true;
    } else if (prop == "height") {
        float h; in >> h;
        setDimensions(m_width, h);
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

// ─── Triangle 
Triangle::Triangle(float base, float height) : m_base(base), m_height(height) {
    figureName = "Triangle";
    m_vertices = {
        {0.f, -height / 2.f},
        {base / 2.f, height / 2.f},
        {-base / 2.f, height / 2.f}
    };
    edges.resize(3);
}

const char* Triangle::getSideName(int idx) const {
    static const char* n[] = {"Right side", "Bottom", "Left side"};
    return (idx >= 0 && idx < 3) ? n[idx] : "Side";
}

void Triangle::setSideLengths(const std::vector<float>& lengths) {
    if (lengths.size() < 3) return;
    float b = std::max(1.f, lengths[0]); 
    float a = std::max(1.f, lengths[1]); 
    float c = std::max(1.f, lengths[2]); 
    float sumBC = b + c, sumAC = a + c, sumAB = a + b;
    if (a >= sumBC) a = sumBC - 1.f;
    if (b >= sumAC) b = sumAC - 1.f;
    if (c >= sumAB) c = sumAB - 1.f;
    float x2 = (c * c + a * a - b * b) / (2.f * a);
    float y2sq = c * c - x2 * x2;
    float y2 = -std::sqrt(std::max(0.f, y2sq)); 
    float cx = (0.f + a + x2) / 3.f;
    float cy = (0.f + 0.f + y2) / 3.f;
    m_vertices = {
        {x2 - cx, y2 - cy},  
        {a - cx, 0.f - cy},  
        {0.f - cx, 0.f - cy} 
    };
    m_base = a;
    m_height = std::abs(y2);
}

std::unique_ptr<Figure> Triangle::clone() const {
    auto copy = std::make_unique<Triangle>(m_base, m_height);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    copy->lockedSides = lockedSides;
    copy->lockedLengths = lockedLengths;
    copy->m_vertices = m_vertices;
    return copy;
}

void Triangle::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "base " << m_base << "\n";
    out << pad << "height " << m_height << "\n";
}

bool Triangle::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "base") {
        float b; in >> b;
        setDimensions(b, m_height);
        return true;
    } else if (prop == "height") {
        float h; in >> h;
        setDimensions(m_base, h);
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

// ─── Hexagon 
Hexagon::Hexagon(float width, float height) : m_width(width), m_height(height) {
    figureName = "Hexagon";
    edges.resize(6);
    m_vertices.resize(6);
    for (int i = 0; i < 6; ++i) {
        float angle = i * 60.f * math::PI / 180.f;
        m_vertices[i] = { (width / 2.f) * std::cos(angle), (height / 2.f) * std::sin(angle) };
    }
}

const char* Hexagon::getSideName(int idx) const {
    return "Side";
}

std::unique_ptr<Figure> Hexagon::clone() const {
    auto copy = std::make_unique<Hexagon>(m_width, m_height);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    copy->lockedSides = lockedSides;
    copy->lockedLengths = lockedLengths;
    copy->m_vertices = m_vertices;
    return copy;
}

void Hexagon::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "width " << m_width << "\n";
    out << pad << "height " << m_height << "\n";
}

bool Hexagon::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "width") {
        float w; in >> w;
        setDimensions(w, m_height);
        return true;
    } else if (prop == "height") {
        float h; in >> h;
        setDimensions(m_width, h);
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

// ─── Rhombus 
Rhombus::Rhombus(float width, float height) : m_width(width), m_height(height) {
    figureName = "Rhombus";
    edges.resize(4);
    m_vertices = {
        {0.f, -height / 2.f},
        {width / 2.f, 0.f},
        {0.f, height / 2.f},
        {-width / 2.f, 0.f}
    };
}

const char* Rhombus::getSideName(int idx) const {
    static const char* n[] = {"Top-R", "Bottom-R", "Bottom-L", "Top-L"};
    return (idx >= 0 && idx < 4) ? n[idx] : "Side";
}

std::unique_ptr<Figure> Rhombus::clone() const {
    auto copy = std::make_unique<Rhombus>(m_width, m_height);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    copy->lockedSides = lockedSides;
    copy->lockedLengths = lockedLengths;
    copy->m_vertices = m_vertices;
    return copy;
}

void Rhombus::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "width " << m_width << "\n";
    out << pad << "height " << m_height << "\n";
}

bool Rhombus::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "width") {
        float w; in >> w;
        setDimensions(w, m_height);
        return true;
    } else if (prop == "height") {
        float h; in >> h;
        setDimensions(m_width, h);
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

// ─── Trapezoid 
Trapezoid::Trapezoid(float topWidth, float bottomWidth, float height)
    : m_topWidth(topWidth), m_bottomWidth(bottomWidth), m_height(height) {
    figureName = "Trapezoid";
    edges.resize(4);
    m_vertices = {
        {-topWidth / 2.f, -height / 2.f},
        {topWidth / 2.f, -height / 2.f},
        {bottomWidth / 2.f, height / 2.f},
        {-bottomWidth / 2.f, height / 2.f}
    };
}

const char* Trapezoid::getSideName(int idx) const {
    static const char* n[] = {"Top", "Right leg", "Bottom", "Left leg"};
    return (idx >= 0 && idx < 4) ? n[idx] : "Side";
}

void Trapezoid::setSideLengths(const std::vector<float>& lengths) {
    if (lengths.size() < 4) return;
    float top = std::max(1.f, lengths[0]);
    float right = std::max(1.f, lengths[1]);
    float bottom = std::max(1.f, lengths[2]);
    float left = std::max(1.f, lengths[3]);
    float D = top - bottom;
    float dx_left, dx_right;
    if (std::abs(D) < 1e-4f) {
        dx_left = 0.f; dx_right = 0.f;
    } else {
        dx_left = (right * right - D * D - left * left) / (2.f * D);
        dx_right = dx_left + D;
    }
    float h = std::sqrt(std::max(1.f, left * left - dx_left * dx_left));
    float BLx = 0.f, BLy = 0.f;
    float BRx = bottom, BRy = 0.f;
    float TRx = BRx + dx_right, TRy = -h;
    float TLx = BLx + dx_left, TLy = -h;
    float cx = (BLx + BRx + TRx + TLx) / 4.f;
    float cy = (BLy + BRy + TRy + TLy) / 4.f;
    m_vertices = {
        {TLx - cx, TLy - cy},
        {TRx - cx, TRy - cy},
        {BRx - cx, BRy - cy},
        {BLx - cx, BLy - cy}
    };
    m_topWidth = top;
    m_bottomWidth = bottom;
    m_height = h;
}

std::unique_ptr<Figure> Trapezoid::clone() const {
    auto copy = std::make_unique<Trapezoid>(m_topWidth, m_bottomWidth, m_height);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    copy->lockedSides = lockedSides;
    copy->lockedLengths = lockedLengths;
    copy->m_vertices = m_vertices;
    return copy;
}

void Trapezoid::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "top_width " << m_topWidth << "\n";
    out << pad << "bottom_width " << m_bottomWidth << "\n";
    out << pad << "height " << m_height << "\n";
}

bool Trapezoid::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "top_width") {
        float t; in >> t;
        setDimensions(t, m_bottomWidth, m_height);
        return true;
    } else if (prop == "bottom_width") {
        float b; in >> b;
        setDimensions(m_topWidth, b, m_height);
        return true;
    } else if (prop == "height") {
        float h; in >> h;
        setDimensions(m_topWidth, m_bottomWidth, h);
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

// ─── Circle 
Circle::Circle(float radiusX, float radiusY) : m_radiusX(radiusX), m_radiusY(radiusY) {
    figureName = "Circle";
    // Circle uses one virtual edge entry for outline style.
    edges.resize(1);
    updateVertices();
}

void Circle::updateVertices() {
    const int detail = 64;
    m_vertices.clear();
    for (int i = 0; i < detail; ++i) {
        float angle = 2.f * math::PI * i / static_cast<float>(detail);
        m_vertices.push_back({ m_radiusX * std::cos(angle), m_radiusY * std::sin(angle) });
    }
}

void Circle::setRadius(float rx, float ry) {
    m_radiusX = rx;
    m_radiusY = ry;
    updateVertices();
}

std::unique_ptr<Figure> Circle::clone() const {
    auto copy = std::make_unique<Circle>(m_radiusX, m_radiusY);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    return copy;
}

void Circle::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "radius_x " << m_radiusX << "\n";
    out << pad << "radius_y " << m_radiusY << "\n";
}

bool Circle::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "radius_x") {
        float rx; in >> rx;
        setRadius(rx, m_radiusY);
        return true;
    } else if (prop == "radius_y") {
        float ry; in >> ry;
        setRadius(m_radiusX, ry);
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

// Note: we let Figure::draw handle the rendering of polygons.
// If special optimized circle drawing is needed, it can be re-enabled here.

void Circle::draw(sf::RenderTarget& target) const {
    PolylineFigure::draw(target);
}

sf::FloatRect Circle::getLocalBoundingBox() const {
    return Figure::getLocalBoundingBox();
}

sf::FloatRect Circle::getBoundingBox() const {
    return Figure::getBoundingBox();
}

// ─── Ellipse 
Ellipse::Ellipse(float focus1X, float focus1Y, float focus2X, float focus2Y) 
    : m_focus1(focus1X, focus1Y), m_focus2(focus2X, focus2Y) {
    figureName = "Ellipse";
    edges.resize(1);
    updateVertices();
}

void Ellipse::updateVertices() {
    // Calculate center and semi-major/minor axes from foci
    sf::Vector2f center = (m_focus1 + m_focus2) / 2.f;
    float dx = m_focus2.x - m_focus1.x;
    float dy = m_focus2.y - m_focus1.y;
    float c = std::sqrt(dx * dx + dy * dy) / 2.f; // distance from center to each focus
    
    // For ellipse: sum of distances from any point to foci is constant = 2a
    // We'll use a = 2c (so the ellipse passes through points at distance 2c from center along major axis)
    float a = std::max(c * 2.f, 1.f); // semi-major axis
    float b = std::sqrt(std::max(a * a - c * c, 0.f)); // semi-minor axis
    
    // Calculate rotation angle of the major axis
    float angle = std::atan2(dy, dx);
    
    const int detail = 64;
    m_vertices.clear();
    for (int i = 0; i < detail; ++i) {
        float t = 2.f * math::PI * i / static_cast<float>(detail);
        float x = a * std::cos(t);
        float y = b * std::sin(t);
        // Rotate and translate to world coordinates relative to center
        float xr = x * std::cos(angle) - y * std::sin(angle);
        float yr = x * std::sin(angle) + y * std::cos(angle);
        m_vertices.push_back({xr, yr});
    }
}

void Ellipse::rotateFocus1AroundCenter(float angleDeg) {
    sf::Vector2f center = (m_focus1 + m_focus2) / 2.f;
    float rad = angleDeg * math::PI / 180.f;
    float dx = m_focus1.x - center.x;
    float dy = m_focus1.y - center.y;
    float newX = center.x + dx * std::cos(rad) - dy * std::sin(rad);
    float newY = center.y + dx * std::sin(rad) + dy * std::cos(rad);
    m_focus1 = sf::Vector2f(newX, newY);
    updateVertices();
}

void Ellipse::rotateFocus2AroundCenter(float angleDeg) {
    sf::Vector2f center = (m_focus1 + m_focus2) / 2.f;
    float rad = angleDeg * math::PI / 180.f;
    float dx = m_focus2.x - center.x;
    float dy = m_focus2.y - center.y;
    float newX = center.x + dx * std::cos(rad) - dy * std::sin(rad);
    float newY = center.y + dx * std::sin(rad) + dy * std::cos(rad);
    m_focus2 = sf::Vector2f(newX, newY);
    updateVertices();
}

std::unique_ptr<Figure> Ellipse::clone() const {
    auto copy = std::make_unique<Ellipse>(m_focus1.x, m_focus1.y, m_focus2.x, m_focus2.y);
    copy->anchor = anchor;
    copy->parentOrigin = parentOrigin;
    copy->fillColor = fillColor;
    copy->rotationAngle = rotationAngle;
    copy->scale = scale;
    copy->edges = edges;
    return copy;
}

void Ellipse::serialize(std::ostream& out, int indent) const {
    PolylineFigure::serialize(out, indent);
    std::string pad(indent, ' ');
    out << pad << "focus1_x " << m_focus1.x << "\n";
    out << pad << "focus1_y " << m_focus1.y << "\n";
    out << pad << "focus2_x " << m_focus2.x << "\n";
    out << pad << "focus2_y " << m_focus2.y << "\n";
}

bool Ellipse::deserialize(const std::string& prop, std::istream& in) {
    if (prop == "focus1_x") {
        float x; in >> x;
        m_focus1.x = x;
        updateVertices();
        return true;
    } else if (prop == "focus1_y") {
        float y; in >> y;
        m_focus1.y = y;
        updateVertices();
        return true;
    } else if (prop == "focus2_x") {
        float x; in >> x;
        m_focus2.x = x;
        updateVertices();
        return true;
    } else if (prop == "focus2_y") {
        float y; in >> y;
        m_focus2.y = y;
        updateVertices();
        return true;
    }
    return PolylineFigure::deserialize(prop, in);
}

void Ellipse::draw(sf::RenderTarget& target) const {
    // First draw the ellipse outline
    PolylineFigure::draw(target);
    
    // Get absolute position of anchor
    sf::Vector2f absAnchor = getAbsoluteAnchor();
    float absRotation = getAbsoluteRotation();
    sf::Vector2f absScale = getAbsoluteScale();
    
    // Draw focus points as visible markers
    float markerRadius = 6.f * absScale.x;
    
    // Transform focus positions to world space
    auto transformFocus = [&](sf::Vector2f focus) -> sf::Vector2f {
        // Apply rotation
        float rad = absRotation * 3.14159265f / 180.f;
        float rotatedX = focus.x * std::cos(rad) - focus.y * std::sin(rad);
        float rotatedY = focus.x * std::sin(rad) + focus.y * std::cos(rad);
        // Apply scale and translate to absolute position
        return sf::Vector2f(
            absAnchor.x + rotatedX * absScale.x,
            absAnchor.y + rotatedY * absScale.y
        );
    };
    
    sf::Vector2f focus1World = transformFocus(m_focus1);
    sf::Vector2f focus2World = transformFocus(m_focus2);
    
    // Focus 1 - red circle with white outline
    sf::CircleShape focus1Shape(markerRadius);
    focus1Shape.setFillColor(sf::Color::Red);
    focus1Shape.setOutlineColor(sf::Color::White);
    focus1Shape.setOutlineThickness(2.f * absScale.x);
    focus1Shape.setOrigin(markerRadius, markerRadius);
    focus1Shape.setPosition(focus1World);
    target.draw(focus1Shape);
    
    // Focus 2 - red circle with white outline
    sf::CircleShape focus2Shape(markerRadius);
    focus2Shape.setFillColor(sf::Color::Red);
    focus2Shape.setOutlineColor(sf::Color::White);
    focus2Shape.setOutlineThickness(2.f * absScale.x);
    focus2Shape.setOrigin(markerRadius, markerRadius);
    focus2Shape.setPosition(focus2World);
    target.draw(focus2Shape);
}

sf::FloatRect Ellipse::getLocalBoundingBox() const {
    return Figure::getLocalBoundingBox();
}

sf::FloatRect Ellipse::getBoundingBox() const {
    return Figure::getBoundingBox();
}


} // namespace core
