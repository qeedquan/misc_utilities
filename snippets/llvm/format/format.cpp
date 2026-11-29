#include "clang/Format/Format.h"
#include "clang/Tooling/Core/Replacement.h"
#include "llvm/Support/raw_ostream.h"
#include <string>
#include <vector>

int main()
{
	std::string Code = "int main(){int x=1;if(x>0){return x;}return 0;}";
	llvm::StringRef FileName = "example.cpp";

	// 1. Choose a predefined style (e.g., LLVM, Google, Chromium, GNU) or load from .clang-format
	auto Style = clang::format::getStyle(clang::format::DefaultFormatStyle,
										 FileName,
										 clang::format::DefaultFallbackStyle);

	if (!Style)
	{
		llvm::errs() << "Failed to get style\n";
		return 1;
	}

	// 2. Define the byte range to format (here, the entire buffer)
	std::vector<clang::tooling::Range> Ranges = {
		clang::tooling::Range(0, Code.size())
	};

	// 3. Calculate formatting replacements
	clang::tooling::Replacements Replaces = clang::format::reformat(*Style, Code, Ranges, FileName);

	// 4. Apply the replacements to get the formatted string
	llvm::Expected<std::string> FormattedCode = clang::tooling::applyAllReplacements(Code, Replaces);

	if (!FormattedCode)
	{
		llvm::errs() << "Formatting failed: "
					 << llvm::toString(FormattedCode.takeError()) << "\n";
		return 1;
	}

	llvm::outs() << *FormattedCode << "\n";
	return 0;
}
