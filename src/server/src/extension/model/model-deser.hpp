#pragma once
#include "extension/model/model-parser.hpp"
#include "extension/render-tree.hpp"
#include <span>

/**
 * Builds the model of every view a batch touched. What was made of an untouched part of the tree
 * is reused, so the cost follows what the batch changed.
 */
ParsedRenderData parseRenderViews(RenderTree &tree, std::span<const RenderTree::View> views);
