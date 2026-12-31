#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>
#include "shape.hpp"

namespace chizhova
{
  class CompositeShape
  {
  public:
    using MergeResult = std::pair< CompositeShape, std::size_t >;

    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other);
    virtual ~CompositeShape();

    void preappend(const Shape& shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const Shape& shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void append(const Shape& shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const Shape& shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void add(std::size_t index, const Shape& shape);
    void add(std::size_t index, const CompositeShape& other);
    void add(std::size_t index, CompositeShape&& other);
    CompositeShape add(std::size_t index, const Shape& shape) const;
    CompositeShape add(std::size_t index, const CompositeShape& other) const;
    CompositeShape add(std::size_t index, CompositeShape&& other) const;

    std::size_t merge();
    MergeResult merge() const;
    std::size_t merge(const Shape& shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    MergeResult merge(const Shape& shape) const;
    MergeResult merge(const CompositeShape& other) const;
    MergeResult merge(CompositeShape&& other) const;

    std::size_t premerge(const Shape& shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    MergeResult premerge(const Shape& shape) const;
    MergeResult premerge(const CompositeShape& other) const;
    MergeResult premerge(CompositeShape&& other) const;

    std::size_t mergeAt(std::size_t index, const Shape& shape);
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    MergeResult mergeAt(std::size_t index, const Shape& shape) const;
    MergeResult mergeAt(std::size_t index, const CompositeShape& other) const;
    MergeResult mergeAt(std::size_t index, CompositeShape&& other) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    struct Entry
    {
      Shape* shape;
      std::size_t references;
    };

    Entry** shapes_ = nullptr;
    std::size_t size_ = 0;

    std::size_t lastIndex() const;
    void checkIndex(std::size_t index) const;
    CompositeShape share() const;
    std::size_t insert(std::size_t index, Entry* const incoming[], std::size_t count, bool distinct);
    std::size_t insertCopy(std::size_t index, const Shape& shape, bool distinct);
    static std::size_t find(Entry* const shapes[], std::size_t count, const Shape* shape);
    void checkNestedShapes(Entry* const incoming[], std::size_t count) const;
    static Entry* cloneEntry(const Shape& shape);
    static void release(Entry* entry) noexcept;
  };

  class PolymorphicCompositeShape final: public Shape, public CompositeShape
  {
  public:
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  };
}

#endif
