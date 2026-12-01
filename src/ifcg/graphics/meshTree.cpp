#include "ifcg/graphics/meshTree.hpp"

namespace ifcg
{
    MeshTree::MeshTree(const MeshTree& other) {
        this->_model = other._model;
        this->_position = other._position;
        for (const auto& child : other._children) {
            this->addChild(child->duplicate());
        }
    }

    void MeshTree::addChild(std::shared_ptr<MeshBase> child) {
        if (child) {
            _children.push_back(child);
        }
    }

    std::shared_ptr<MeshBase> MeshTree::duplicate() const {
        return std::make_shared<MeshTree>(*this);
    }

    void MeshTree::draw(glm::mat4 parentModel) {
        parentModel *= localTransform();
        for (const auto& child : _children) {
            if (child) {
                child->draw(parentModel);
            }
        }
    }

    std::shared_ptr<MeshBase> MeshTree::getChild(std::size_t index) const
    {
        if (index < _children.size())
        {
            return _children[index];
        }
        return nullptr;
    };

};