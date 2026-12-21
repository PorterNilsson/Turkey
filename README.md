# Turkey

<p align="center">
  <img src="logo.svg" alt="Turkey language mascot: a monkey holding a tortoise" width="260">
</p>

<p align="center"><strong>A compiled language built around explicit data, predictable interfaces, and direct control of the machine.</strong></p>

Turkey is an early-stage language project. This repository currently documents its direction; the compiler, syntax, and standard library are not implemented yet. The goal is to bring together strong static typing, exhaustive data modeling, composition, and a stable native ABI.

## Goals and planned features

- **Static, nominal, strong typing.** Types have declared identities, and type errors are caught during compilation.
- **Product and sum types.** Structs compose product types; tagged variants represent alternatives. Pattern matching must be exhaustive.
- **Composition over inheritance.** Turkey has structs and interfaces, with no classes or inheritance. Interfaces are resolved without dynamic dispatch.
- **No null values.** APIs represent absence and failure with explicit optional and result types.
- **Predictable grammar parsing.** The language grammar is intended to be regular. Turkey should use its own non-backtracking regex engine to parse it, with a linear-time guarantee in source length for a fixed grammar and no catastrophic backtracking. The grammar and engine are design goals, not implemented features.
- **Predictable layouts.** Types cannot contain themselves by value; recursive structures use pointers. Integer widths are explicit (`uint8` and wider practical sizes), and the primitive unit of text and binary data is `byte`, not `char`.
- **Immutable strings.** Strings are immutable byte sequences. Their encoding and text-processing conventions remain to be specified.
- **Native compilation.** Turkey programs compile to native code and aim to provide a stable ABI, static and shared libraries, and compiler IR alongside libraries for link-time optimization and cross-library inlining.
- **Explicit runtime boundary.** Turkey aims to own the final call path to the system-call interface, through an operating-system library or direct Linux calls where appropriate.
- **Separate data and call stacks.** The runtime and compiler are intended to keep program data and call frames on distinct stacks.
- **Memory safety.** The preferred direction is an ownership model that prevents invalid memory access. SafeStack, using a software-managed safe stack rather than a hardware shadow stack, is also being considered as a default hardening measure for programs and libraries.
- **Fixed-address code by default.** The current goal is non-PIE output. Platform behavior and security trade-offs need to be resolved as the target model is specified.
- **Batteries-included standard library.** Common functionality should ship with the language, with a coherent, stable foundation for applications.
- **Self-hosting, eventually.** The long-term goal is to implement the compiler in Turkey once the language is mature enough.

## Modules and imports

Turkey's module tree is based on directories. Each directory is a module, and a same-named `.trky` file in that directory defines the module's own declarations. Child directories are child modules. Importing a module exposes its public declarations, but does not implicitly expose its child modules; code that uses a child imports that child directly.

For example, a standard-library layout could look like this:

```text
standard_library/
└── input_output/
    ├── input_output.trky
    ├── print/
    │   └── print.trky
    └── file/
        └── file.trky
```

`import standard_library/input_output` imports the `input_output` module and its own public declarations. It does not expose the `print` or `file` child modules. A program that needs one of those imports it directly, for example `import standard_library/input_output/print`. Source files such as `print.trky` organize a module's implementation; they are not themselves import targets.

Modules define their own qualified alias, which is used consistently by importing code. Imports spell the alias in parentheses, and the compiler requires it to match the module's declared alias. For example, the module at `standard_library/input_output` could declare `module std.io`; importing it would be written `import standard_library/input_output (std.io)`. The compiler rejects a mismatched alias such as `import standard_library/input_output (std.input_output)`. Calls then use `std.io.print(...)`. Qualified aliases allow modules to share a final component such as `io` while keeping their full names distinct.

Turkey uses PascalCase for type names and sum-type variants. For example, a process module could define `std.process.ExitCode` with variants `Success`, `Failure`, and `Other(uint32)`. Functions and variables use lower camelCase. The program entry point has an explicit return type; a proposed signature is:

```text
import standard_library/input_output (std.io)
import standard_library/process (std.process)

function main(arguments: Array<StringView>) returns std.process.ExitCode {
    std.io.print("Hello, World!")

    return std.process.ExitCode.Success
}
```

The proposed argument type is an array of `StringView`s. The runtime owns the argument bytes and keeps them valid for the duration of `main`; the views let the program read each argument without copying it. Mutability of the array container is a separate choice from the read-only nature of each string view. The source-level `ExitCode` value is mapped to an operating-system process status by the runtime when `main` returns. The mapping for success, failure, and numeric codes remains to be specified.

### Strings and borrowed views

`String` is intended to own its bytes and be mutable. Its storage can be built on an owned byte array. `StringView` is a user-facing type that holds a read-only pointer to the first byte and a length; it does not own or copy those bytes. A view can represent all of a string or a selected range. The compiler tracks which source keeps the bytes alive, so a view cannot outlive that source.

The lifetime is part of the view type, written conceptually as `StringView<Lifetime>`. A function returning a view states its relationship to an input in its type:

```text
function first_word<Lifetime>(text: StringView<Lifetime>) returns StringView<Lifetime>
```

At a call site, `->(message)` explicitly ties the resulting view to `message`, without requiring a lifetime block or borrow marker on the call itself:

```text
let message: String = String.from("hello world")
let word: StringView ->(message) = first_word(message.view())
std.io.print(word)
```

The compiler rejects using `word` after `message` is no longer alive. Exact lifetime type and annotation syntax, string encoding, and byte-versus-text indexing rules remain to be specified.

The standard library uses unquoted module paths. Project-local modules and external dependencies use quoted paths rooted at the project root, for example `import "src/rendering"` or `import "vendor/image_tools"`. Relative paths are not resolved from the importing file's directory, so moving a source file does not silently change what its imports mean.

Projects will have a root manifest, tentatively named `Turkey.toml`, to identify the project root and declare project metadata and external dependencies. The manifest format and dependency fields are not specified yet. The import path remains an explicit project-root path rather than an implicit package-name lookup.

## Roadmap

The project is still defining the language, so this roadmap describes the intended order of work rather than committed release dates:

1. Specify the core syntax and constrain the grammar to a regular grammar.
2. Design and implement Turkey's regex engine for grammar parsing, choosing a non-backtracking approach with documented complexity guarantees.
3. Build the compiler front end around that parser, then add type checking and native code generation.
4. Develop the runtime and standard library, and evaluate the ABI and target platform choices.
5. Consider self-hosting once the language and toolchain are mature.

## Open design questions

Several choices are still exploratory:

- **Closures:** whether to include closures, and what capture and lifetime rules they should follow.
- **Generics:** whether and how to support parametric types and functions, including their ABI and code-generation model. Compile-time meta-programming is one possibility.
- **Memory safety:** how much safety should come from ownership rules versus compiler-inserted SafeStack protection.
- **Strings:** how byte strings, Unicode text, and conversions fit together in the standard library.
- **Borrowed views:** the precise lifetime type syntax and rules for constructing, returning, and storing views.
- **Targets and system calls:** which operating systems and architectures to support first, and where Turkey's system-call boundary belongs on each.
- **ABI and IR:** how to define a stable ABI and distribute IR so separately built libraries can participate in LTO.
- **Module details:** the root manifest format, dependency declarations, visibility rules between parent and child modules, module alias declarations, and alias collision rules.

These remain open design topics, not implemented functionality.

## Project status

Turkey is at the language-design stage. There is no compiler, build system, executable example, or standard library in this repository yet. The goals and roadmap above describe intended work, not working features.

## Contributing

There is no implementation or contribution workflow to build yet. Useful contributions include design discussion, terminology, and examples that clarify the goals above.
