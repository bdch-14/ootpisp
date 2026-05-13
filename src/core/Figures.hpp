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
    
    // Get ellipse foci positions in local coordinates
    std::pair<sf::Vector2f, sf::Vector2f> getFoci() const;
    // Toggle focus visibility
    void setShowFoci(bool show) { m_showFoci = show; }
    bool getShowFoci() const { return m_showFoci; }
    
private:
    void updateVertices();
    float m_radiusX, m_radiusY;
    bool m_showFoci = false;
};

} // namespace core
