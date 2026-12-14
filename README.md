# Turkey

<p align="center">
  <img src="logo.svg" alt="Turkey language mascot: a monkey holding a tortoise" width="260">
</p>

<p align="center"><strong>A compiled language built around explicit data, predictable interfaces, and direct control of the machine.</strong></p>

Turkey is an early-stage language project. This repository currently documents its direction; its compiler, syntax, and standard library are not implemented yet. The design is intended to bring together strong static typing, exhaustive data modeling, composition, and a stable native ABI.

## Design goals

- **Static, nominal, strong typing.** Types have declared identities, and type errors are caught during compilation.
- **Product and sum types.** Structs compose product types; tagged variants represent alternatives. Pattern matching must be exhaustive.
- **Composition over inheritance.** Turkey has structs and interfaces, with no classes or inheritance. Interfaces are resolved without dynamic dispatch.
- **No null values.** APIs represent absence and failure with explicit optional and result types.
- **Predictable layouts.** Types cannot contain themselves by value; recursive structures use pointers. Integer widths are explicit (`uint8` and wider practical sizes), and the primitive unit of text and binary data is `byte`, not `char`.
- **Immutable strings.** Strings are immutable byte sequences. Their encoding and text-processing conventions remain to be specified.
- **Native compilation.** Turkey programs compile to native code and aim to provide a stable ABI, static and shared libraries, and compiler IR alongside libraries for link-time optimization and cross-library inlining.
- **Explicit runtime boundary.** Turkey aims to own the final call path to the system-call interface, through an operating-system library or direct Linux calls where appropriate.
- **Separate data and call stacks.** The runtime and compiler are intended to keep program data and call frames on distinct stacks.
- **Memory safety.** The preferred direction is an ownership model that prevents invalid memory access. SafeStack, using a software-managed safe stack rather than a hardware shadow stack, is also being considered as a default hardening measure for programs and libraries.
- **Fixed-address code by default.** The current goal is non-PIE output, which avoids address randomization for program code. Platform behavior and security trade-offs need to be resolved as the target model is specified.
- **Batteries-included standard library.** Common functionality should ship with the language, with a coherent, stable foundation for applications.
- **Self-hosting, eventually.** The long-term goal is to implement the compiler in Turkey once the language is mature enough.

## Open design questions

Several choices are still exploratory:

- **Closures:** whether to include closures, and what capture and lifetime rules they should follow.
- **Generics:** whether and how to support parametric types and functions, including their ABI and code-generation model. (Probably compile-time meta-programming)
- **Memory safety:** how much safety should come from ownership rules versus compiler-inserted SafeStack protection.
- **Strings:** how byte strings, Unicode text, and conversions fit together in the standard library.
- **Targets and system calls:** which operating systems and architectures to support first, and where Turkey's system-call boundary belongs on each.
- **ABI and IR:** how to define a stable ABI and distribute IR so separately built libraries can participate in LTO.

These are design topics, not promises of existing functionality.

## Project status

Turkey is at the language-design stage. There is no compiler, build system, executable example, or standard library in this repository yet. As those pieces take shape, this README will be updated to distinguish working features from planned ones.

## Contributing

There is not yet a contribution workflow or implementation to build. For now, useful contributions include design discussion, terminology, and examples that clarify the goals above.
