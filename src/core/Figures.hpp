#pragma once

#include "PolylineFigure.hpp"

namespace core {

class Rectangle : public PolylineFigure {
public:
    Rectangle(float width, float height);
    std::string typeName() const override { return "rectangle"; }
    const char* getSideName(int idx) const override;
    void setSideLengths(const std::vector<float>& lengths) override;
    std::unique_ptr<Figure> clone() const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    float getWidth() const { return m_width; }
    float getHeight() const { return m_height; }
    void setDimensions(float w, float h) { m_width = w; m_height = h; }
private:
    float m_width, m_height;
};

class Triangle : public PolylineFigure {
public:
    Triangle(float base, float height);
    std::string typeName() const override { return "triangle"; }
    const char* getSideName(int idx) const override;
    void setSideLengths(const std::vector<float>& lengths) override;
    std::unique_ptr<Figure> clone() const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    float getBase() const { return m_base; }
    float getHeight() const { return m_height; }
    void setDimensions(float b, float h) { m_base = b; m_height = h; }
private:
    float m_base, m_height;
};

class Hexagon : public PolylineFigure {
public:
    Hexagon(float width, float height);
    std::string typeName() const override { return "hexagon"; }
    const char* getSideName(int idx) const override;
    std::unique_ptr<Figure> clone() const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    float getWidth() const { return m_width; }
    float getHeight() const { return m_height; }
    void setDimensions(float w, float h) { m_width = w; m_height = h; }
private:
    float m_width, m_height;
};

class Rhombus : public PolylineFigure {
public:
    Rhombus(float width, float height);
    std::string typeName() const override { return "rhombus"; }
    const char* getSideName(int idx) const override;
    std::unique_ptr<Figure> clone() const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    float getWidth() const { return m_width; }
    float getHeight() const { return m_height; }
    void setDimensions(float w, float h) { m_width = w; m_height = h; }
private:
    float m_width, m_height;
};

class Trapezoid : public PolylineFigure {
public:
    Trapezoid(float topWidth, float bottomWidth, float height);
    std::string typeName() const override { return "trapezoid"; }
    const char* getSideName(int idx) const override;
    void setSideLengths(const std::vector<float>& lengths) override;
    std::unique_ptr<Figure> clone() const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    float getTopWidth() const { return m_topWidth; }
    float getBottomWidth() const { return m_bottomWidth; }
    float getHeight() const { return m_height; }
    void setDimensions(float topW, float bottomW, float h) { m_topWidth = topW; m_bottomWidth = bottomW; m_height = h; }
private:
    float m_topWidth, m_bottomWidth, m_height;
};

class Circle : public PolylineFigure {
public:
    Circle(float radiusX, float radiusY);
    std::string typeName() const override { return "circle"; }
    std::unique_ptr<Figure> clone() const override;
    bool hasSideLengths() const override { return false; }
    bool hasUniformEdge() const override { return true; }
    void draw(sf::RenderTarget& target) const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    
    sf::FloatRect getBoundingBox() const override;
    sf::FloatRect getLocalBoundingBox() const override;

    float getRadiusX() const { return m_radiusX; }
    float getRadiusY() const { return m_radiusY; }
    void setRadius(float rx, float ry);
    
private:
    void updateVertices();
    float m_radiusX, m_radiusY;
};

class Ellipse : public PolylineFigure {
public:
    Ellipse(float focus1X, float focus1Y, float focus2X, float focus2Y);
    std::string typeName() const override { return "ellipse"; }
    std::unique_ptr<Figure> clone() const override;
    bool hasSideLengths() const override { return false; }
    bool hasUniformEdge() const override { return true; }
    void draw(sf::RenderTarget& target) const override;
    void serialize(std::ostream& out, int indent) const override;
    bool deserialize(const std::string& prop, std::istream& in) override;
    
    sf::FloatRect getBoundingBox() const override;
    sf::FloatRect getLocalBoundingBox() const override;

    sf::Vector2f getFocus1() const { return m_focus1; }
    sf::Vector2f getFocus2() const { return m_focus2; }
    void setFocus1(sf::Vector2f f) { m_focus1 = f; updateVertices(); }
    void setFocus2(sf::Vector2f f) { m_focus2 = f; updateVertices(); }
    void setFoci(sf::Vector2f f1, sf::Vector2f f2) { m_focus1 = f1; m_focus2 = f2; updateVertices(); }
    
    // Rotate one focus around the center by angle (degrees)
    void rotateFocus1AroundCenter(float angleDeg);
    void rotateFocus2AroundCenter(float angleDeg);
    
private:
    void updateVertices();
    sf::Vector2f m_focus1, m_focus2;
};

} // namespace core
