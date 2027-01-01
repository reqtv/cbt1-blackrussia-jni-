// by reqtv & larevisegod
#ifndef __TABLE_H
#define __TABLE_H

#ifdef _MSC_VER
#pragma warning( push )
#endif

#include "DS_List.h"
#include "DS_BPlusTree.h"

#define _TABLE_BPLUS_TREE_ORDER 16
#define _TABLE_MAX_COLUMN_NAME_LENGTH 32



namespace DataStructures
{

	
	
	
	
	
	class Table
	{
	public:
			
		enum ColumnType
		{
			
			NUMERIC,

			
			STRING,

			
			BINARY
		};
		
		
		
		struct Cell
		{
			Cell();
			~Cell();
			Cell(int intValue, char *charValue, ColumnType type);
			void Clear(void);
			
			
			void Set(int input);

			
			void Set(char *input);

			
			void Set(char *input, int inputLength);

			
			void Get(int *output);

			
			void Get(char *output);

			
			void Get(char *output, int *outputLength);

			
			Cell& operator = ( const Cell& input );
			Cell( const Cell & input);

			bool isEmpty;
			int i;
			char *c;
		};

		
		
		struct ColumnDescriptor
		{
			ColumnDescriptor();
			~ColumnDescriptor();
			ColumnDescriptor(char cn[_TABLE_MAX_COLUMN_NAME_LENGTH],ColumnType ct);

			char columnName[_TABLE_MAX_COLUMN_NAME_LENGTH];
			ColumnType columnType;
		};

		
		struct Row
		{
			
			DataStructures::List<Cell*> cells;

			
			void UpdateCell(unsigned columnIndex, int value);

			
			void UpdateCell(unsigned columnIndex, char *str);

			
			void UpdateCell(unsigned columnIndex, int byteLength, char *data);
		};
		
		
		enum FilterQueryType
		{
			QF_EQUAL,
			QF_NOT_EQUAL,
			QF_GREATER_THAN,
			QF_LESS_THAN,
			QF_IS_EMPTY,
			QF_NOT_EMPTY,
		};

		
		struct FilterQuery
		{
			FilterQuery();
			~FilterQuery();
			FilterQuery(unsigned column, Cell *cell, FilterQueryType op);

			unsigned columnIndex;
			Cell *cellValue;
			FilterQueryType operation;
		};

		
		enum SortQueryType
		{
			QS_INCREASING_ORDER,
			QS_DECREASING_ORDER,
		};
		
		
		struct SortQuery
		{
			
			unsigned columnIndex;

			
			SortQueryType operation;
		};

		
		Table();

		
		~Table();

		
		
		
		
		unsigned AddColumn(char columnName[_TABLE_MAX_COLUMN_NAME_LENGTH], ColumnType columnType);

		
		
		void RemoveColumn(unsigned columnIndex);

		
		
		
		
		unsigned ColumnIndex(char columnName[_TABLE_MAX_COLUMN_NAME_LENGTH]);

		
		
		
		char* ColumnName(unsigned index);

		
		
		
		ColumnType GetColumnType(unsigned index);

		
		
		unsigned GetColumnCount(void) const;

		
		
		unsigned GetRowCount(void) const;

		
		
		
		
		
		
		
		
		
		Table::Row* AddRow(unsigned rowId);
		Table::Row* AddRow(unsigned rowId, DataStructures::List<Cell> &initialCellValues);

		
		
		void RemoveRow(unsigned rowId);

		
		
		void RemoveRows(Table *tableContainingRowIDs);

		
		
		
        
		
		
		bool UpdateCell(unsigned rowId, unsigned columnIndex, int value);
		bool UpdateCell(unsigned rowId, unsigned columnIndex, char *str);
		bool UpdateCell(unsigned rowId, unsigned columnIndex, int byteLength, char *data);

		
		
		
		
		Row* GetRowByID(unsigned rowId);

		
		
		
		
		Row* GetRowByIndex(unsigned rowIndex);

		
		
		
		
		
		
		
		
		void QueryTable(unsigned *columnSubset, unsigned numColumnSubset, FilterQuery *inclusionFilters, unsigned numInclusionFilters, unsigned *rowIds, unsigned numRowIDs, Table *result);

		
		
		
		
		
		
		
		void SortTable(Table::SortQuery *sortQueries, unsigned numSortQueries, Table::Row** out);

		
		void Clear(void);

		
		
		
		
		
		
		void PrintRow(char *out, int outLength, char columnDelineator, bool printDelineatorForBinary, Table::Row* inputRow);

		
		DataStructures::List<ColumnDescriptor>& GetColumns(void);

		
		DataStructures::BPlusTree<unsigned, Row*, _TABLE_BPLUS_TREE_ORDER>& GetRows(void);

		
		DataStructures::Page<unsigned, DataStructures::Table::Row*, _TABLE_BPLUS_TREE_ORDER> * GetListHead(void);

	protected:
		Table::Row* AddRowColumns(unsigned rowId, Row *row, DataStructures::List<unsigned> columnIndices);

		void DeleteRow(Row *row);

		void QueryRow(DataStructures::List<unsigned> &inclusionFilterColumnIndices, DataStructures::List<unsigned> &columnIndicesToReturn, unsigned key, Table::Row* row, FilterQuery *inclusionFilters, Table *result);

		
		
		DataStructures::BPlusTree<unsigned, Row*, _TABLE_BPLUS_TREE_ORDER> rows;

		
		DataStructures::List<ColumnDescriptor> columns;
	};
}

#ifdef _MSC_VER
#pragma warning( pop )
#endif

#endif
