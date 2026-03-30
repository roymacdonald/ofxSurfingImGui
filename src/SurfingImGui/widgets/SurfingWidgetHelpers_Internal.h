#pragma once

// Internal helpers for ofxSurfingImGui widget implementations.
// Consolidates boilerplate patterns that were duplicated across
// Sliders.h, ButtonsToggles.h, and other widget headers.
// Not intended for direct use by addon consumers.

#include "ofMain.h"
#include "imgui.h"
#include "LayoutHelpers.h"

#include <string>
#include <type_traits>

namespace ofxImGuiSurfing
{
namespace detail
{
	// Resolves a widget name from a user-provided name string and a parameter name.
	// Replaces the 7-line block duplicated 10+ times across widget files:
	//   if (name == "-1") name = parameter.getName();
	//   bool bHasID = ofIsStringInString(name, "##");
	//   if (bHasID) { auto ss = ofSplitString(name, "##", true, true); name = ss[0]; }
	//--------------------------------------------------------------
	inline std::string resolveParamName(const std::string& inputName, const std::string& paramName)
	{
		std::string name = (inputName == "-1") ? paramName : inputName;
		bool bHasID = ofIsStringInString(name, "##");
		if (bHasID)
		{
			auto ss = ofSplitString(name, "##", true, true);
			name = ss[0];
		}
		return name;
	}

	// Default size for widgets that take separate w, h parameters.
	// Replaces: if (w == -1) w = ImGui::GetContentRegionAvail().x;
	//           if (h == -1) h = getWidgetsHeightUnit();
	//--------------------------------------------------------------
	inline void resolveDefaultSize(float& w, float& h)
	{
		if (w == -1) w = ImGui::GetContentRegionAvail().x;
		if (h == -1) h = getWidgetsHeightUnit();
	}

	// Default size for HSlider-style widgets that take an ImVec2 size.
	// Replaces the 6-line block:
	//   float w = ImGui::GetContentRegionAvail().x;
	//   float h = ImGui::GetContentRegionAvail().y;
	//   float spcx = ImGui::GetStyle().ItemSpacing.x;
	//   float spcy = ImGui::GetStyle().ItemSpacing.y;
	//   if (sz.x == -1) sz.x = w - spcx;
	//   if (sz.y == -1) sz.y = h - spcy;
	//--------------------------------------------------------------
	inline void resolveHSliderSize(ImVec2& sz)
	{
		float w = ImGui::GetContentRegionAvail().x;
		float h = ImGui::GetContentRegionAvail().y;
		float spcx = ImGui::GetStyle().ItemSpacing.x;
		float spcy = ImGui::GetStyle().ItemSpacing.y;
		if (sz.x == -1) sz.x = w - spcx;
		if (sz.y == -1) sz.y = h - spcy;
	}

} // namespace detail
} // namespace ofxImGuiSurfing
