# IEPForge

IEPForge is a C++ library for extracting **semantic intent** from NIEM Information Exchange Package (IEP) sample XML documents.

It bridges the gap between **schema structure** (XSD) and **transaction behavior** by walking IEP instance documents, preserving document order and comments, and emitting structured signals that can be consumed by pluggable processors.

IEPForge is designed to be schema-agnostic, domain-agnostic, and extensible.

---

## Why IEPForge Exists

In NIEM-based specifications (including FBI EBTS), many critical rules are **not expressed in XSD**:

- Field-to-record mappings
- Required vs optional intent
- Cardinality expectations
- Transaction-specific semantics
- Human-authored rules embedded in XML comments

These rules are typically documented only in:
- IEP sample XML
- Inline comments
- Human-readable guidance

IEPForge extracts this intent directly from the source of truth — the IEP templates themselves.

---

## What IEPForge Does

IEPForge:

- Walks IEP / sample XML documents
- Preserves **document order**
- Associates **preceding XML comments** with elements
- Resolves element QNames correctly (namespace-aware)
- Emits structured traversal events
- Enables plugins to build transaction models, rules, or UI definitions

IEPForge **does not**:
- Parse or validate XSDs
- Enforce domain rules directly
- Perform ANSI/NIST or binary encoding
- Mutate schema data

Those responsibilities belong to downstream consumers.

---

## Architecture Overview
IEP Sample XML
│
▼
IEPTemplateWalker
│
▼
Structured traversal events
│
▼
Plugins (e.g. EBTS)
│
▼
Transaction profiles / rules / UI models

---

## Core Components

### IEPTemplateWalker
A namespace-aware XML walker that:
- Traverses instance documents
- Buffers and attaches XML comments
- Emits ordered element visit events
- Remains completely domain-agnostic

### Plugin System
Plugins consume walker events to derive meaning.
Examples:
- EBTS field-to-record mappings
- Transaction profiles
- Validation rule scaffolding
- Wizard-style UI definitions

---

## Relationship to NXSD

IEPForge is designed to work alongside **NXSD**, a standalone XSD processing library.

- NXSD handles schema structure, types, enums, and facets
- IEPForge handles transaction intent and semantics

Neither library depends on the other’s internal implementation.

---

## Design Principles

- **Separation of concerns**
- **Schema ≠ semantics**
- **Comments are first-class data**
- **No hardcoded transaction logic**
- **Pluggable domain processors**
- **Test-driven extraction**

---

## Status

IEPForge is under active development.

Current capabilities:
- Fully functional template walker
- Plugin system
- Comprehensive unit test coverage

---

## License

MIT

---

## Contributing

Contributions are welcome, especially:
- Additional domain plugins
- Walker edge cases
- Performance improvements
- Documentation and examples

---

## Disclaimer

*IEPForge is not affiliated with NIEM, the FBI, or CJIS.
It is an independent open-source project intended to simplify and automate the consumption of NIEM-based exchange specifications.*